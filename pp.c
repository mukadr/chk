#define _POSIX_C_SOURCE 200809L     /* for stat, which C has nothing like: see is_once */

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include "alloc.h"
#include "builtins.h"
#include "chk.h"
#include "error.h"
#include "pp.h"
#include "sema.h"

static void predefine(struct pp *pp, const char *definition, int is_standard);
static void command_line_macro(struct pp *pp, const char *option);
static void undef(struct pp *pp, struct token directive);
static void force_include(struct pp *pp, const char *name);
static void predefine_date_time(struct pp *pp);
static void predefine_target(struct pp *pp, const struct target *target);

/*
 * How the file being read stands as a guarded header, all one #ifndef
 * section (see struct known_path), as GCC and Clang check it: nothing has come yet;
 * its first directive was an #ifndef, whose #endif hasn't come; that #endif
 * has come, and nothing after it but whitespace; or it is no guarded header,
 * as a token or a directive came outside the section, or an #elif or an #else
 * in it, at its own level.
 */
enum {
    GUARD_START,
    GUARD_INSIDE,
    GUARD_AFTER,
    GUARD_NONE
};

/*
 * Start reading src, the text of the file filename. The macros that C
 * predefines with a fixed value (C99 6.10.8) are there from the start: chk is
 * a C99 implementation, and a hosted one, with a library, unless
 * -ffreestanding makes it a freestanding one, as for a kernel: then
 * __STDC_HOSTED__ is 0. So are __DATE__ and __TIME__, fixed for the
 * run, and the macros that describe the target. __LINE__ and __FILE__ are not
 * in the table: see builtin_value. The -D and -U options come last, in order.
 * Then the files of -include options are read, in order, before src.
 */
void pp_init(struct pp *pp, const char *filename, const char *src, const struct options *options)
{
    int i;

    scanner_init(&pp->sc, filename, src);
    pp->sc.gnu = options->gnu;
    pp->path = filename;
    pp->dir = -1;
    pp->options = options;
    pp->includes = NULL;
    pp->nincludes = 0;
    pp->macros = NULL;
    pp->nmacros = 0;
    pp->ifs = NULL;
    pp->nifs = 0;
    pp->expanding = NULL;
    pp->has_peeked = 0;
    pp->pending_bol = 0;
    pp->pending_space = 0;
    pp->counter = 0;
    pp->base_file = filename;
    pp->pack = 0;
    pp->packs = NULL;
    pp->npacks = 0;
    pp->guard = GUARD_START;
    for (i = 0; i < PATH_BUCKETS; i++)
        pp->paths[i] = NULL;
    pp->once = NULL;
    pp->nonce = 0;
    predefine(pp, "__STDC__ 1", 1);
    predefine(pp, options->freestanding ? "__STDC_HOSTED__ 0" : "__STDC_HOSTED__ 1", 1);
    predefine(pp, "__STDC_VERSION__ 199901L", 1);
    predefine_date_time(pp);
    predefine_target(pp, options->target);
    if (options->gnu) {         /* GNU C: chk claims to be GCC 16.2.1, the GCC it parses the extensions of */
        predefine(pp, "__GNUC__ 16", 0);
        predefine(pp, "__GNUC_MINOR__ 2", 0);
        predefine(pp, "__GNUC_PATCHLEVEL__ 1", 0);
        predefine(pp, "__GNUC_STDC_INLINE__ 1", 0);
    }
    for (i = 0; options->macros[i] != NULL; i++)
        command_line_macro(pp, options->macros[i]);
    for (i = 0; options->forced[i] != NULL; i++)
        ;
    while (i > 0)       /* the last is entered first, so that the first is read first */
        force_include(pp, options->forced[--i]);
}

/*
 * Read the whole file into a NUL-terminated buffer, or return NULL, with errno
 * set, if it can't be opened.
 */
char *read_file(const char *path)
{
    FILE *fp;
    char *buf;
    long size;

    fp = fopen(path, "rb");
    if (fp == NULL)
        return NULL;
    if (fseek(fp, 0, SEEK_END) != 0) {
        fprintf(stderr, "chk: fseek: %s\n", strerror(errno));
        exit(1);
    }
    size = ftell(fp);
    if (size < 0) {
        fprintf(stderr, "chk: ftell: %s\n", strerror(errno));
        exit(1);
    }
    if (fseek(fp, 0, SEEK_SET) != 0) {
        fprintf(stderr, "chk: fseek: %s\n", strerror(errno));
        exit(1);
    }
    buf = malloc(size + 1);
    if (buf == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        exit(1);
    }
    if (fread(buf, 1, size, fp) != (size_t)size) {
        perror(path);
        exit(1);
    }
    buf[size] = '\0';
    fclose(fp);
    return buf;
}

static void expand_argument(struct pp *pp, struct token *toks, int n, struct token **out, int *nout);

/*
 * Report an error at token t. A token made with no file is in the one being
 * read. The caller goes on: a directive with an error does nothing more, and
 * the rest of its line is skipped.
 */
static void pp_error(struct pp *pp, struct token t, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    report_error(t.file != NULL ? t.file : pp->sc.filename, t.line, t.col, fmt, ap);
    va_end(ap);
}

/* Do two tokens have the same text? */
static int same_text(struct token a, struct token b)
{
    return a.len == b.len && memcmp(a.start, b.start, a.len) == 0;
}

/* Is the text of t the word w? */
static int is_word(struct token t, const char *w)
{
    return t.len == (int)strlen(w) && memcmp(t.start, w, t.len) == 0;
}

/*
 * Is t an identifier, to the preprocessor? Keywords are too: they mean
 * nothing until the parser, so #define inline is fine.
 */
static int is_identifier(struct token t)
{
    return t.name != 0;
}

/*
 * The name __VA_ARGS__ stands for the arguments of a '...', and may be used
 * nowhere but in the body of a macro that has one (C99 6.10.3). Report it if
 * t, which is somewhere else, is that name.
 */
static void reject_va_args(struct pp *pp, struct token t)
{
    if (is_word(t, "__VA_ARGS__"))
        pp_error(pp, t, "'__VA_ARGS__' can only be used in the body of a variadic macro");
}

/*
 * The macro named by t, a name the scanner read, or NULL. Every identifier the
 * preprocessor reads is looked up, so this is an index into an array, with no
 * text compared.
 */
static struct macro *find_macro(struct pp *pp, struct token t)
{
    return t.name < pp->nmacros ? pp->macros[t.name] : NULL;
}

/* Make m the macro of the name t, or, if m is NULL, t the name of no macro. */
static void set_macro(struct pp *pp, struct token t, struct macro *m)
{
    int i, room;

    if (t.name >= pp->nmacros) {
        room = 2 * t.name + 1;
        pp->macros = grow(pp->macros, room * sizeof(*pp->macros));
        for (i = pp->nmacros; i < room; i++)
            pp->macros[i] = NULL;
        pp->nmacros = room;
    }
    pp->macros[t.name] = m;
}

/* Is t one of GNU C's operators that test what GCC has, such as __has_attribute? */
static int is_has_operator(struct pp *pp, struct token t)
{
    return pp->options->gnu && (is_word(t, "__has_attribute") || is_word(t, "__has_builtin"));
}

/*
 * Is t the name of a macro that C predefines, and chk works out where it is
 * used, rather than keeping it in pp->macros? See builtin_value. In GNU C,
 * GCC's __COUNTER__ is too, and so are __has_attribute and __has_builtin, which
 * work like function-like macros: see has_operator.
 */
static int is_builtin(struct pp *pp, struct token t)
{
    return is_word(t, "__LINE__") || is_word(t, "__FILE__") ||
        (pp->options->gnu && (is_word(t, "__COUNTER__") || is_word(t, "__BASE_FILE__"))) || is_has_operator(pp, t);
}

/*
 * Is t the name of a macro, for #ifdef, #ifndef and defined: one #define made,
 * or one of those predefined that has no #define, __LINE__ and __FILE__ (C99
 * 6.10.8 names them macros).
 */
static int is_defined(struct pp *pp, struct token t)
{
    return find_macro(pp, t) != NULL || is_builtin(pp, t);
}

/*
 * The attributes GCC 16 knows on x86, as __has_attribute gives them in GNU C:
 * plain, and with the scope gnu::. A GNU attribute is 1 either way; one C23
 * also has is its version plain, and gnu:: may not know it. Each value is
 * GCC's. Sorted by name, as strcmp orders them.
 */
static const struct {
    const char *name;
    long plain;
    int gnu;
} gnu_attributes[] = {
    { "access", 1L, 1 }, { "alias", 1L, 1 }, { "aligned", 1L, 1 }, { "alloc_align", 1L, 1 }, { "alloc_size", 1L, 1 },
    { "always_inline", 1L, 1 }, { "artificial", 1L, 1 }, { "assume", 1L, 1 }, { "assume_aligned", 1L, 1 },
    { "btf_decl_tag", 1L, 1 }, { "btf_type_tag", 1L, 1 }, { "cdecl", 1L, 1 }, { "cf_check", 1L, 1 },
    { "cleanup", 1L, 1 }, { "cold", 1L, 1 }, { "common", 1L, 1 }, { "const", 1L, 1 }, { "constructor", 1L, 1 },
    { "copy", 1L, 1 }, { "counted_by", 1L, 1 }, { "deprecated", 202311L, 1 }, { "designated_init", 1L, 1 },
    { "destructor", 1L, 1 }, { "error", 1L, 1 }, { "expected_throw", 1L, 1 }, { "externally_visible", 1L, 1 },
    { "fallthrough", 202311L, 1 }, { "fastcall", 1L, 1 }, { "fd_arg", 1L, 1 }, { "fd_arg_read", 1L, 1 },
    { "fd_arg_write", 1L, 1 }, { "fentry_name", 1L, 1 }, { "fentry_section", 1L, 1 }, { "flag_enum", 1L, 1 },
    { "flatten", 1L, 1 }, { "force_align_arg_pointer", 1L, 1 }, { "format", 1L, 1 }, { "format_arg", 1L, 1 },
    { "function_return", 1L, 1 }, { "gcc_struct", 1L, 1 }, { "gnu_inline", 1L, 1 }, { "hardbool", 1L, 1 },
    { "hot", 1L, 1 }, { "ifunc", 1L, 1 }, { "indirect_branch", 1L, 1 }, { "indirect_return", 1L, 1 },
    { "interrupt", 1L, 1 }, { "leaf", 1L, 1 }, { "malloc", 1L, 1 }, { "may_alias", 1L, 1 },
    { "maybe_unused", 202311L, 0 }, { "mode", 1L, 1 }, { "ms_abi", 1L, 1 }, { "ms_hook_prologue", 1L, 1 },
    { "ms_struct", 1L, 1 }, { "musttail", 1L, 1 }, { "naked", 1L, 1 }, { "no_address_safety_analysis", 1L, 1 },
    { "no_caller_saved_registers", 1L, 1 }, { "no_icf", 1L, 1 }, { "no_instrument_function", 1L, 1 },
    { "no_profile_instrument_function", 1L, 1 }, { "no_reorder", 1L, 1 }, { "no_sanitize", 1L, 1 },
    { "no_sanitize_address", 1L, 1 }, { "no_sanitize_coverage", 1L, 1 }, { "no_sanitize_thread", 1L, 1 },
    { "no_sanitize_undefined", 1L, 1 }, { "no_split_stack", 1L, 1 }, { "no_stack_limit", 1L, 1 },
    { "no_stack_protector", 1L, 1 }, { "nocf_check", 1L, 1 }, { "noclone", 1L, 1 }, { "nocommon", 1L, 1 },
    { "nodirect_extern_access", 1L, 1 }, { "nodiscard", 202311L, 0 }, { "noinit", 1L, 1 }, { "noinline", 1L, 1 },
    { "noipa", 1L, 1 }, { "nonnull", 1L, 1 }, { "nonnull_if_nonzero", 1L, 1 }, { "nonstring", 1L, 1 },
    { "noplt", 1L, 1 }, { "noreturn", 202311L, 1 }, { "nothrow", 1L, 1 }, { "null_terminated_string_arg", 1L, 1 },
    { "objc_nullability", 1L, 1 }, { "optimize", 1L, 1 }, { "packed", 1L, 1 }, { "patchable_function_entry", 1L, 1 },
    { "persistent", 1L, 1 }, { "pure", 1L, 1 }, { "regparm", 1L, 1 }, { "reproducible", 202311L, 1 },
    { "retain", 1L, 1 }, { "returns_nonnull", 1L, 1 }, { "returns_twice", 1L, 1 }, { "scalar_storage_order", 1L, 1 },
    { "section", 1L, 1 }, { "sentinel", 1L, 1 }, { "simd", 1L, 1 }, { "sseregparm", 1L, 1 },
    { "stack_protect", 1L, 1 }, { "stdcall", 1L, 1 }, { "strict_flex_array", 1L, 1 }, { "strub", 1L, 1 },
    { "symver", 1L, 1 }, { "sysv_abi", 1L, 1 }, { "tainted_args", 1L, 1 }, { "target", 1L, 1 },
    { "target_clones", 1L, 1 }, { "target_version", 1L, 1 }, { "thiscall", 1L, 1 }, { "tls_model", 1L, 1 },
    { "transparent_union", 1L, 1 }, { "unavailable", 1L, 1 }, { "uninitialized", 1L, 1 },
    { "unsequenced", 202311L, 1 }, { "unused", 1L, 1 }, { "used", 1L, 1 }, { "vector_size", 1L, 1 },
    { "visibility", 1L, 1 }, { "warn_if_not_aligned", 1L, 1 }, { "warn_unused", 1L, 1 },
    { "warn_unused_result", 1L, 1 }, { "warning", 1L, 1 }, { "weak", 1L, 1 }, { "weakref", 1L, 1 },
    { "zero_call_used_regs", 1L, 1 },
};

/*
 * The name after #define or #undef, which must be on the directive's line. If
 * it isn't a name, that is reported, and the token returned has length 0.
 */
static struct token macro_name(struct pp *pp, struct token directive)
{
    struct token name;

    if (at_line_end(&pp->sc)) {
        pp_error(pp, directive, "'#%.*s' needs a macro name", directive.len, directive.start);
        directive.len = 0;
        return directive;
    }
    next_token(&pp->sc, &name);
    if (!is_identifier(name)) {
        pp_error(pp, name, "a macro name must be an identifier, not '%.*s'", name.len, name.start);
        name.len = 0;
        return name;
    }
    reject_va_args(pp, name);
    return name;
}

/*
 * Are two definitions of a macro the same? A macro may be defined again only
 * the same way (C99 6.10.3): both function-like with the same parameters, or
 * both not, and the same replacement list: the same tokens, with whitespace
 * between the same ones, though not as much. Whitespace before the first
 * doesn't count, nor does any between the parameters.
 */
static int same_definition(struct macro *a, struct macro *b)
{
    int i;

    if (a->is_function != b->is_function || a->nparams != b->nparams || a->nbody != b->nbody)
        return 0;
    for (i = 0; i < a->nparams; i++) {
        if (!same_text(a->params[i], b->params[i]))
            return 0;
    }
    for (i = 0; i < a->nbody; i++) {
        if (!same_text(a->body[i], b->body[i]))
            return 0;
        if (i > 0 && a->body[i].space != b->body[i].space)
            return 0;
    }
    return 1;
}

/* Add t at the end of the list *toks of *n tokens. */
static void append(struct token **toks, int *n, struct token t)
{
    if (may_be_full(*n))
        *toks = grow(*toks, (*n > 0 ? 2 * *n : 1) * sizeof(**toks));
    (*toks)[(*n)++] = t;
}

/* Add the character c at the end of the text *buf of *len characters. */
static void append_char(char **buf, size_t *len, char c)
{
    if (may_be_full(*len))
        *buf = grow(*buf, *len > 0 ? 2 * *len : 1);
    (*buf)[(*len)++] = c;
}

/*
 * macro-parameters:
 *     identifier-list? ')'
 *     '...' ')'
 *     identifier-list ',' '...' ')'
 *     identifier-list '...' ')'                      GNU C
 *
 * identifier-list:
 *     identifier (',' identifier)*
 *
 * The parameters of a function-like macro, after its '(', up to and
 * including the ')'. There may be none: #define f() 1. A '...' (C99) makes
 * the macro variadic, and is kept as a last parameter named __VA_ARGS__, so
 * the body treats it like any other. GNU C may name it instead, with the
 * '...' right after the last name, #define f(fmt, args...): the body then
 * uses that name, and __VA_ARGS__ is no parameter. Returns 0 after an error.
 */
static int parse_params(struct pp *pp, struct macro *m)
{
    struct token t;
    int i;

    for (;;) {
        if (at_line_end(&pp->sc)) {
            pp_error(pp, m->name, "missing ')' in the parameters of macro '%.*s'", m->name.len,
                m->name.start);
            return 0;
        }
        next_token(&pp->sc, &t);
        if (t.kind == TOK_RPAREN && m->nparams == 0)
            return 1;
        if (t.kind == TOK_ELLIPSIS) {
            m->is_variadic = 1;
            t.start = "__VA_ARGS__";
            t.len = (int)strlen(t.start);
            append(&m->params, &m->nparams, t);
            if (at_line_end(&pp->sc))
                continue;   /* reported above */
            next_token(&pp->sc, &t);
            if (t.kind != TOK_RPAREN)
                pp_error(pp, t, "expected ')' after '...', found '%.*s'", t.len, t.start);
            return t.kind == TOK_RPAREN;
        }
        if (!is_identifier(t)) {
            pp_error(pp, t, "expected a parameter name, found '%.*s'", t.len, t.start);
            return 0;
        }
        reject_va_args(pp, t);
        for (i = 0; i < m->nparams; i++) {
            if (same_text(m->params[i], t)) {
                pp_error(pp, t, "duplicate macro parameter '%.*s'", t.len, t.start);
                return 0;
            }
        }
        append(&m->params, &m->nparams, t);
        if (at_line_end(&pp->sc))
            continue;   /* reported above */
        next_token(&pp->sc, &t);
        if (t.kind == TOK_RPAREN)
            return 1;
        if (t.kind == TOK_ELLIPSIS && !pp->options->gnu) {
            pp_error(pp, t, "a named '...', as in '%.*s...', is GNU C", m->params[m->nparams - 1].len,
                m->params[m->nparams - 1].start);
            return 0;
        }
        if (t.kind == TOK_ELLIPSIS) {
            m->is_variadic = 1;
            if (at_line_end(&pp->sc))
                continue;   /* reported above */
            next_token(&pp->sc, &t);
            if (t.kind != TOK_RPAREN)
                pp_error(pp, t, "expected ')' after '...', found '%.*s'", t.len, t.start);
            return t.kind == TOK_RPAREN;
        }
        if (t.kind != TOK_COMMA) {
            pp_error(pp, t, "expected ',' or ')' after a macro parameter, found '%.*s'", t.len, t.start);
            return 0;
        }
    }
}

/* The index of the parameter of m named by t, or -1. */
static int param_index(struct macro *m, struct token t)
{
    int i;

    for (i = 0; i < m->nparams; i++) {
        if (same_text(m->params[i], t))
            return i;
    }
    return -1;
}

/*
 * Check the body of m. __VA_ARGS__ may be in it only if m is variadic, with
 * a '...' that has no name of its own (see parse_params). A '##'
 * joins the tokens on its two sides, so it can't be at either end (C99
 * 6.10.3.3). In a function-like macro, each '#' must be followed by a
 * parameter, which it makes a string of (C99 6.10.3.2); in an object-like
 * macro a '#' is an ordinary token. Returns 0 if an operator has no operand,
 * as expand counts on it.
 */
static int check_body(struct pp *pp, struct macro *m)
{
    int i;

    for (i = 0; i < m->nbody; i++) {
        if (!m->is_variadic || !is_word(m->params[m->nparams - 1], "__VA_ARGS__"))
            reject_va_args(pp, m->body[i]);
        if (m->body[i].kind == TOK_HASHHASH) {
            if (i == 0 || i + 1 == m->nbody) {
                pp_error(pp, m->body[i], "'##' can't be at either end of a macro body");
                return 0;
            }
            m->has_paste = 1;
        }
        if (m->is_function && m->body[i].kind == TOK_HASH &&
            (i + 1 == m->nbody || param_index(m, m->body[i + 1]) < 0)) {
            pp_error(pp, m->body[i], "'#' must be followed by a macro parameter");
            return 0;
        }
    }
    return 1;
}

/*
 * The macros C predefines keep their meaning, and so does the operator
 * defined: none of them may be the name in a #define or an #undef (C99
 * 6.10.8). The predefined macros are those in the table that predefine made,
 * and __LINE__ and __FILE__, which aren't in it. Returns 0 if name is one.
 */
static int check_redefinable(struct pp *pp, struct token directive, struct token name)
{
    struct macro *m = find_macro(pp, name);

    if (is_word(name, "defined")) {
        pp_error(pp, name, "can't #%.*s 'defined': it is an operator", directive.len, directive.start);
        return 0;
    }
    if (is_builtin(pp, name) || (m != NULL && m->is_predefined)) {
        pp_error(pp, name, "can't #%.*s '%.*s': %s predefines it", directive.len, directive.start, name.len,
            name.start, is_has_operator(pp, name) ? "GNU C" : "C");
        return 0;
    }
    return 1;
}

/*
 * control-line:
 *     '#' 'define' identifier replacement-list new-line
 *     '#' 'define' identifier '(' macro-parameters replacement-list new-line
 *
 * The rest of the line is the replacement list, kept as tokens. A '(' right
 * after the name, with no space, makes a function-like macro; with a space,
 * #define f (x), the '(' starts the replacement list. Returns the macro: the
 * old one, if there is one already; or NULL after an error that leaves none.
 */
static struct macro *define(struct pp *pp, struct token directive)
{
    struct macro *m, *old;
    struct token t;

    m = grow(NULL, sizeof(*m));
    m->name = macro_name(pp, directive);
    if (m->name.len == 0 || !check_redefinable(pp, directive, m->name)) {
        skip_line(&pp->sc);
        return NULL;
    }
    m->is_function = 0;
    m->is_variadic = 0;
    m->is_predefined = 0;
    m->params = NULL;
    m->nparams = 0;
    m->body = NULL;
    m->nbody = 0;
    m->has_paste = 0;
    if (*pp->sc.cur == '(') {
        next_token(&pp->sc, &t);
        m->is_function = 1;
        if (!parse_params(pp, m)) {
            skip_line(&pp->sc);
            return NULL;
        }
    }
    while (!at_line_end(&pp->sc)) {
        next_token(&pp->sc, &t);
        append(&m->body, &m->nbody, t);
    }
    if (!check_body(pp, m))
        return NULL;
    old = find_macro(pp, m->name);
    if (old != NULL) {
        if (!same_definition(old, m))
            pp_error(pp, m->name, "macro '%.*s' redefined differently", m->name.len, m->name.start);
        return old;
    }
    set_macro(pp, m->name, m);
    return m;
}

/*
 * Define a macro as if by #define and then definition, which is read from the
 * file <built-in>. The tokens point into definition, so it must last. A macro
 * of C's own, is_standard, can't be defined again or undefined.
 */
static void predefine(struct pp *pp, const char *definition, int is_standard)
{
    struct scanner file = pp->sc;
    struct token directive;

    scanner_init(&pp->sc, "<built-in>", definition);
    pp->sc.gnu = pp->options->gnu;
    memset(&directive, 0, sizeof(directive));
    directive.kind = TOK_IDENT;
    directive.start = "define";
    directive.len = 6;
    directive.file = "<built-in>";
    define(pp, directive)->is_predefined = is_standard;
    pp->sc = file;
}

/*
 * Carry out a -D or a -U option, without its '-', as GCC does: Dname is
 * #define name 1, Dname=value is #define name value, and Uname is #undef name.
 * They follow the rules of the directives, so a -D may not redefine a macro
 * differently, nor redefine or undefine one C predefines. Errors name the file
 * <command line>, and chk stops there. The text lives as long as the macro.
 */
static void command_line_macro(struct pp *pp, const char *option)
{
    struct scanner file = pp->sc;
    struct token directive;
    size_t len = strlen(option + 1);
    char *text = alloc(len + 3);
    const char *eq = strchr(option + 1, '=');

    memcpy(text, option + 1, len + 1);
    if (option[0] == 'D' && eq != NULL)
        text[eq - (option + 1)] = ' ';
    else if (option[0] == 'D')
        memcpy(text + len, " 1", 3);
    scanner_init(&pp->sc, "<command line>", text);
    pp->sc.gnu = pp->options->gnu;
    memset(&directive, 0, sizeof(directive));
    directive.kind = TOK_IDENT;
    directive.start = option[0] == 'D' ? "define" : "undef";
    directive.len = (int)strlen(directive.start);
    directive.file = "<command line>";
    if (option[0] == 'D')
        define(pp, directive);
    else
        undef(pp, directive);
    if (error_count() > 0)
        exit(1);
    pp->sc = file;
}

/*
 * Predefine __DATE__ and __TIME__, the date and time chk runs at, as strings
 * like "Mar  5 2026" (a space, not a 0, before a day under 10) and
 * "14:07:09" (C99 6.10.8). It is the local time, unless SOURCE_DATE_EPOCH is
 * set: then it is that many seconds after the start of 1970, in UTC, as other
 * compilers do, so that the same source gives the same output every time.
 */
static void predefine_date_time(struct pp *pp)
{
    static const char *const months[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    const char *epoch = getenv("SOURCE_DATE_EPOCH");
    char *date, *clock, *end;
    unsigned long seconds;
    time_t now;
    struct tm *tm;

    if (epoch != NULL) {
        errno = 0;
        seconds = strtoul(epoch, &end, 10);
        now = (time_t)seconds;
        if (!isdigit((unsigned char)epoch[0]) || *end != '\0' || errno == ERANGE || (unsigned long)now != seconds) {
            fprintf(stderr, "chk: SOURCE_DATE_EPOCH must be a number of seconds, not '%s'\n", epoch);
            exit(1);
        }
        tm = gmtime(&now);
    } else {
        now = time(NULL);
        tm = localtime(&now);
    }
    if (tm == NULL) {
        fprintf(stderr, "chk: can't tell the date\n");
        exit(1);
    }
    date = grow(NULL, 64);      /* the year has at most 10 digits */
    clock = grow(NULL, 64);
    sprintf(date, "__DATE__ \"%s %2d %d\"", months[tm->tm_mon], tm->tm_mday, tm->tm_year + 1900);
    sprintf(clock, "__TIME__ \"%02d:%02d:%02d\"", tm->tm_hour, tm->tm_min, tm->tm_sec);
    predefine(pp, date, 1);
    predefine(pp, clock, 1);
}

/* Is kind an unsigned integer type? Plain char is not one of them: whether it is signed depends on the target. */
static int is_unsigned_kind(enum type_kind kind)
{
    return kind == TY_BOOL || kind == TY_UCHAR || kind == TY_USHORT || kind == TY_UINT || kind == TY_ULONG ||
        kind == TY_ULLONG;
}

/* GCC's spelling of an integer type, as in its __SIZE_TYPE__: long unsigned int. */
static const char *gcc_type_name(enum type_kind kind)
{
    switch (kind) {
    case TY_SHORT:
        return "short int";
    case TY_USHORT:
        return "short unsigned int";
    case TY_INT:
        return "int";
    case TY_UINT:
        return "unsigned int";
    case TY_LONG:
        return "long int";
    case TY_ULONG:
        return "long unsigned int";
    case TY_LLONG:
        return "long long int";
    case TY_ULLONG:
        return "long long unsigned int";
    default:
        return "?";     /* the targets use none of the others */
    }
}

/*
 * The suffix that gives a constant the type kind, as in 0x7fffffffL, a long.
 * A short has none, as GCC writes its constants: they are promoted to int.
 */
static const char *constant_suffix(enum type_kind kind)
{
    switch (kind) {
    case TY_UINT:
        return "U";
    case TY_LONG:
        return "L";
    case TY_ULONG:
        return "UL";
    case TY_LLONG:
        return "LL";
    case TY_ULLONG:
        return "ULL";
    default:
        return "";
    }
}

/*
 * Predefine the macro name as the largest value of the integer type kind on
 * the target, as GCC writes it: in hexadecimal, a 7f or ff for each byte of
 * the type, and the type's suffix. A 4-byte long's is 0x7fffffffL. Where the
 * target follows Clang, it is in decimal, as Clang writes it: 2147483647L.
 * The text lives until chk ends, as the macro's tokens point into it.
 */
static void predefine_max(struct pp *pp, const struct target *target, const char *name, enum type_kind kind)
{
    /* the largest values of 1, 2, 4 and 8 bytes, signed and unsigned */
    static const char *const decimal[4][2] = {
        { "127", "255" },
        { "32767", "65535" },
        { "2147483647", "4294967295" },
        { "9223372036854775807", "18446744073709551615" }
    };
    char *definition;
    size_t len;
    int i, size;

    size = basic_size(target, kind);
    definition = alloc(strlen(name) + 2 * size + 24);
    if (target->clang_limits) {
        for (i = 0; (1 << i) < size; i++)
            ;
        sprintf(definition, "%s %s%s", name, decimal[i][is_unsigned_kind(kind)], constant_suffix(kind));
        predefine(pp, definition, 0);
        return;
    }
    len = sprintf(definition, "%s 0x%s", name, is_unsigned_kind(kind) ? "ff" : "7f");
    for (i = 1; i < size; i++)
        len += sprintf(definition + len, "ff");
    strcpy(definition + len, constant_suffix(kind));
    predefine(pp, definition, 0);
}

/* Predefine the macro name as the GCC spelling of the integer type kind. */
static void predefine_type(struct pp *pp, const char *name, enum type_kind kind)
{
    char *definition;

    definition = alloc(strlen(name) + strlen(gcc_type_name(kind)) + 2);
    sprintf(definition, "%s %s", name, gcc_type_name(kind));
    predefine(pp, definition, 0);
}

/*
 * Predefine the macros, GCC's, that give the target's limits and the types of
 * size_t, ptrdiff_t and wchar_t. GCC's own headers are made of them: its
 * <limits.h> defines INT_MAX as __INT_MAX__, and its <stddef.h> makes size_t
 * of __SIZE_TYPE__, which it takes to be long unsigned int when it is not
 * defined, wrongly for i386.
 */
static void predefine_limits(struct pp *pp, const struct target *target)
{
    predefine(pp, "__CHAR_BIT__ 8", 0);
    predefine_max(pp, target, "__SCHAR_MAX__", TY_SCHAR);
    predefine_max(pp, target, "__SHRT_MAX__", TY_SHORT);
    predefine_max(pp, target, "__INT_MAX__", TY_INT);
    predefine_max(pp, target, "__LONG_MAX__", TY_LONG);
    predefine_max(pp, target, "__LONG_LONG_MAX__", TY_LLONG);
    predefine_max(pp, target, "__WCHAR_MAX__", target->wchar_type);
    if (target->clang_limits)
        ;   /* OpenBSD's Clang defines no __WCHAR_MIN__, as newer Clangs do: its <stdint.h> has its own */
    else if (is_unsigned_kind(target->wchar_type) && constant_suffix(target->wchar_type)[0] != '\0')
        predefine(pp, "__WCHAR_MIN__ 0U", 0);
    else if (is_unsigned_kind(target->wchar_type))
        predefine(pp, "__WCHAR_MIN__ 0", 0);    /* an unsigned short, -fshort-wchar, which promotes to int */
    else
        predefine(pp, "__WCHAR_MIN__ (-__WCHAR_MAX__ - 1)", 0);
    predefine_type(pp, "__SIZE_TYPE__", target->size_type);
    predefine_type(pp, "__PTRDIFF_TYPE__", target->ptrdiff_type);
    predefine_type(pp, "__WCHAR_TYPE__", target->wchar_type);
}

/*
 * Predefine a macro whose definition fmt prints, in at most size bytes with
 * the '\0'. The text lives until chk ends, as the macro's tokens point into it.
 */
static void predefinef(struct pp *pp, size_t size, const char *fmt, ...)
{
    char *definition;
    va_list ap;

    definition = alloc(size);
    va_start(ap, fmt);
    vsprintf(definition, fmt, ap);
    va_end(ap);
    predefine(pp, definition, 0);
}

/*
 * Write to out the number text, as GCC writes a floating limit, d.ddd...e+x
 * with 36 digits, rounded to digits significant digits, as Clang writes it:
 * 3.40282346638528859811704183484516925e+38 is 3.40282347e+38 with 9. The
 * digits are rounded as text, so the machine chk runs on needn't have the
 * target's floating types. out has room for digits + 16 characters.
 */
static void round_digits(char *out, const char *text, int digits)
{
    char d[64];
    const char *c, *e;
    int n = 0, i, exp;

    e = strchr(text, 'e');
    for (c = text; c < e && n < (int) sizeof(d); c++) {
        if (*c >= '0' && *c <= '9')
            d[n++] = *c;
    }
    for (i = n; i < digits; i++)
        d[i] = '0';
    exp = atoi(e + 1);
    if (n > digits && d[digits] >= '5') {
        for (i = digits - 1; i >= 0 && d[i] == '9'; i--)
            d[i] = '0';
        if (i >= 0) {
            d[i]++;
        } else {        /* 9.99... rounds up to 10.0... */
            d[0] = '1';
            exp++;
        }
    }
    sprintf(out, "%c.%.*se%+d", d[0], digits - 1, d + 1, exp);
}

/*
 * Predefine the <float.h> macros, GCC's, of a floating type: __FLT_MAX__ and
 * the like, for the type that name stands for, FLT, DBL or LDBL. A value is
 * written as GCC writes it for that type: open, the number, suffix and close.
 * That is 3.40282346638528859811704183484516925e+38F for a float, and for a
 * double ((double)1.79769313486231570814527423731704357e+308L). With digits,
 * the number is rounded to that many, as Clang writes it.
 */
static void predefine_float(struct pp *pp, const char *name, const struct float_format *f, const char *open,
    const char *suffix, const char *close, int digits)
{
    char max[64], epsilon[64], min[64];

    if (digits > 0) {
        round_digits(max, f->max, digits);
        round_digits(epsilon, f->epsilon, digits);
        round_digits(min, f->min, digits);
    } else {
        strcpy(max, f->max);
        strcpy(epsilon, f->epsilon);
        strcpy(min, f->min);
    }
    predefinef(pp, 64, "__%s_MANT_DIG__ %d", name, f->mant_dig);
    predefinef(pp, 64, "__%s_DIG__ %d", name, f->dig);
    predefinef(pp, 64, "__%s_MIN_EXP__ (%d)", name, f->min_exp);
    predefinef(pp, 64, "__%s_MIN_10_EXP__ (%d)", name, f->min_10_exp);
    predefinef(pp, 64, "__%s_MAX_EXP__ %d", name, f->max_exp);
    predefinef(pp, 64, "__%s_MAX_10_EXP__ %d", name, f->max_10_exp);
    predefinef(pp, 128, "__%s_MAX__ %s%s%s%s", name, open, max, suffix, close);
    predefinef(pp, 128, "__%s_EPSILON__ %s%s%s%s", name, open, epsilon, suffix, close);
    predefinef(pp, 128, "__%s_MIN__ %s%s%s%s", name, open, min, suffix, close);
}

/*
 * Predefine GCC's macros for the target's sizes, in bytes, and its byte order.
 * Every target chk knows is little-endian. __SIZEOF_INT128__ says there is an
 * __int128, as GCC has on a target whose long is 8 bytes, in C too.
 */
static void predefine_sizes(struct pp *pp, const struct target *target)
{
    static const struct {
        const char *name;
        enum type_kind kind;
    } sizes[] = {
        { "__SIZEOF_SHORT__", TY_SHORT }, { "__SIZEOF_INT__", TY_INT }, { "__SIZEOF_LONG__", TY_LONG },
        { "__SIZEOF_LONG_LONG__", TY_LLONG }, { "__SIZEOF_FLOAT__", TY_FLOAT }, { "__SIZEOF_DOUBLE__", TY_DOUBLE },
        { "__SIZEOF_LONG_DOUBLE__", TY_LDOUBLE }
    };
    size_t i;

    for (i = 0; i < ARRAY_SIZE(sizes); i++)
        predefinef(pp, strlen(sizes[i].name) + 4, "%s %d", sizes[i].name, basic_size(target, sizes[i].kind));
    if (has_int128(target))
        predefinef(pp, 24, "__SIZEOF_INT128__ %d", basic_size(target, TY_INT128));
    predefinef(pp, 24, "__SIZEOF_POINTER__ %d", target->pointers.size);
    predefinef(pp, 24, "__SIZEOF_SIZE_T__ %d", basic_size(target, target->size_type));
    predefinef(pp, 24, "__SIZEOF_PTRDIFF_T__ %d", basic_size(target, target->ptrdiff_type));
    predefinef(pp, 24, "__SIZEOF_WCHAR_T__ %d", basic_size(target, target->wchar_type));
    predefine(pp, "__ORDER_LITTLE_ENDIAN__ 1234", 0);
    predefine(pp, "__ORDER_BIG_ENDIAN__ 4321", 0);
    predefine(pp, "__ORDER_PDP_ENDIAN__ 3412", 0);
    predefine(pp, "__BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__", 0);
    if (!target->clang_limits)
        predefine(pp, "__FLOAT_WORD_ORDER__ __ORDER_LITTLE_ENDIAN__", 0);   /* Clang has none */
}

/*
 * Predefine the macros, GCC's, that its <float.h> is made of: it defines
 * DBL_MAX as __DBL_MAX__, and so on for each of float, double and long double
 * (C99 5.2.4.2.2). DECIMAL_DIG is for the widest type, long double.
 */
static void predefine_floats(struct pp *pp, const struct target *target)
{
    predefine(pp, "__FLT_RADIX__ 2", 0);
    predefinef(pp, 64, "__FLT_EVAL_METHOD__ %d", target->flt_eval_method);
    predefinef(pp, 64, "__DECIMAL_DIG__ %d", target->long_double_format->decimal_dig);
    if (target->clang_limits) {     /* to each type's DECIMAL_DIG, and a double's as it is */
        predefine_float(pp, "FLT", target->float_format, "", "F", "", target->float_format->decimal_dig);
        predefine_float(pp, "DBL", target->double_format, "", "", "", target->double_format->decimal_dig);
        predefine_float(pp, "LDBL", target->long_double_format, "", "L", "", target->long_double_format->decimal_dig);
        return;
    }
    predefine_float(pp, "FLT", target->float_format, "", "F", "", 0);
    predefine_float(pp, "DBL", target->double_format, "((double)", "L", ")", 0);
    predefine_float(pp, "LDBL", target->long_double_format, "", "L", "", 0);
}

/*
 * Predefine the macros that describe the target, the machine a program is
 * for: its processor, its data model and its system, as its entry in target.c
 * lists them. __CHAR_UNSIGNED__ is defined where plain char is unsigned, as
 * GCC does: glibc's <limits.h> chooses CHAR_MIN by it. They are not C's, so a
 * program may undefine them, as GCC allows. tests/target/macros.c checks that
 * chk and the compiler that built it agree on the default target. So are the
 * limits of its types: see predefine_limits and predefine_floats. They are
 * written as GCC writes them, or as Clang does where Clang is the system's
 * compiler, as on OpenBSD: the same values, spelled otherwise.
 */
static void predefine_target(struct pp *pp, const struct target *target)
{
    const char *const *m;

    for (m = target->macros; *m != NULL; m++)
        predefine(pp, *m, 0);
    if (!target->char_signed)
        predefine(pp, "__CHAR_UNSIGNED__ 1", 0);
    predefine_limits(pp, target);
    predefine_sizes(pp, target);
    predefine_floats(pp, target);
}

/*
 * The macro name after #undef, #ifdef or #ifndef, which must be the last thing
 * on the line. As macro_name's, its length is 0 if it is no name.
 */
static struct token last_macro_name(struct pp *pp, struct token directive)
{
    struct token name, extra;

    name = macro_name(pp, directive);
    if (name.len > 0 && !at_line_end(&pp->sc)) {
        next_token(&pp->sc, &extra);
        pp_error(pp, extra, "extra tokens after '#%.*s %.*s'", directive.len, directive.start, name.len,
            name.start);
    }
    skip_line(&pp->sc);
    return name;
}

/*
 * control-line:
 *     '#' 'undef' identifier new-line
 *
 * Forgets a macro. A name that isn't one is fine: there is nothing to forget.
 * A macro C predefines can't be forgotten.
 */
static void undef(struct pp *pp, struct token directive)
{
    struct token name;

    name = last_macro_name(pp, directive);
    if (name.len > 0 && check_redefinable(pp, directive, name))
        set_macro(pp, name, NULL);
}

/*
 * What chk knows of path, or NULL if nothing yet. If add isn't 0, a path not
 * known yet is added, knowing nothing: it is kept, so it must last.
 */
static struct known_path *known_path(struct pp *pp, const char *path, int add)
{
    struct known_path **list, *k;
    const char *c;
    unsigned long h = 0;

    for (c = path; *c != '\0'; c++)
        h = h * 31 + (unsigned char)*c;
    list = &pp->paths[h & (PATH_BUCKETS - 1)];
    for (k = *list; k != NULL; k = k->next) {
        if (strcmp(k->path, path) == 0)
            return k;
    }
    if (!add)
        return NULL;
    k = alloc(sizeof(*k));
    k->path = path;
    k->next = *list;
    *list = k;
    return k;
}

/* Record the file being read, now at its end, as a guarded header. */
static void remember_guard(struct pp *pp)
{
    known_path(pp, pp->path, 1)->guard = pp->guard_name;
}

/*
 * Is the file at path one that had a #pragma once? The path itself may be new:
 * "x.h" and <x.h> with -I . find one file as x.h and as ./x.h, so the file is
 * what is compared. What is found out about the path is remembered, which
 * keeps it if it is new.
 */
static int is_once(struct pp *pp, const char *path)
{
    struct known_path *k;
    struct stat st;
    int i;

    if (pp->nonce == 0)
        return 0;
    k = known_path(pp, path, 0);
    if (k != NULL && k->once)
        return 1;
    if (stat(path, &st) != 0)
        return 0;
    for (i = 0; i < pp->nonce; i++) {
        if (pp->once[i].st_dev == st.st_dev && pp->once[i].st_ino == st.st_ino) {
            known_path(pp, path, 1)->once = 1;
            return 1;
        }
    }
    return 0;
}

/*
 * once-pragma:
 *     'once'
 *
 * Record that the file being read is not to be read again: a later #include
 * of it is passed over. It is an extension, but every compiler has it. Like
 * GCC, chk takes it anywhere in the file, and whatever follows it on the line.
 */
static void pragma_once(struct pp *pp)
{
    struct stat st;

    if (is_once(pp, pp->path) || stat(pp->path, &st) != 0)
        return;
    pp->once = grow(pp->once, (pp->nonce + 1) * sizeof(*pp->once));
    pp->once[pp->nonce++] = st;
    known_path(pp, pp->path, 1)->once = 1;
}

/* How many if-sections were open when the file being read began: it can't close them. */
static int outer_ifs(struct pp *pp)
{
    return pp->nincludes > 0 ? pp->includes[pp->nincludes - 1].nifs : 0;
}

/*
 * Check an #elif or an #else, and put it in place of the directive before it
 * in pp->ifs: an if-section must be open, and must not have had its #else
 * yet. A missing #endif is then reported at the last of them. Returns 0 if no
 * if-section is open, so that the directive means nothing.
 */
static int next_group(struct pp *pp, struct token directive)
{
    if (pp->nifs == outer_ifs(pp)) {
        pp_error(pp, directive, "'#%.*s' without '#if'", directive.len, directive.start);
        skip_line(&pp->sc);
        return 0;
    }
    if (pp->guard == GUARD_INSIDE && pp->nifs - 1 == pp->guard_ifs)
        pp->guard = GUARD_NONE;     /* the #ifndef that might guard the file has another group */
    if (is_word(pp->ifs[pp->nifs - 1], "else")) {
        if (is_word(directive, "else"))
            pp_error(pp, directive, "a second '#else' for the same '#if'");
        else
            pp_error(pp, directive, "'#elif' after '#else'");
        return 1;       /* its #else stays */
    }
    pp->ifs[pp->nifs - 1] = directive;
    return 1;
}

/* Check that the line of an #else or an #endif ends after its name. */
static void check_line_end(struct pp *pp, struct token directive)
{
    struct token extra;

    if (!at_line_end(&pp->sc)) {
        next_token(&pp->sc, &extra);
        pp_error(pp, extra, "extra tokens after '#%.*s'", directive.len, directive.start);
        skip_line(&pp->sc);
    }
}

/*
 * else-group:
 *     '#' 'else' new-line group?
 *
 * Whether its group is kept is up to the caller: it is if no group before it
 * was. Returns 0 if no if-section is open: see next_group.
 */
static int else_line(struct pp *pp, struct token directive)
{
    if (!next_group(pp, directive))
        return 0;
    check_line_end(pp, directive);
    return 1;
}

/*
 * endif-line:
 *     '#' 'endif' new-line
 *
 * Closes the innermost if-section.
 */
static void endif(struct pp *pp, struct token directive)
{
    if (pp->nifs == outer_ifs(pp)) {
        pp_error(pp, directive, "'#%.*s' without '#if'", directive.len, directive.start);
        skip_line(&pp->sc);
        return;
    }
    check_line_end(pp, directive);
    pp->nifs--;
    if (pp->guard == GUARD_INSIDE && pp->nifs == pp->guard_ifs)
        pp->guard = GUARD_AFTER;
}

static int if_value(struct pp *pp, struct token directive);

/*
 * elif-group:
 *     '#' 'elif' conditional-expression new-line group?
 *
 * Skip a group that is left out, up to the directive that ends it. If kept is
 * 0, no group of the if-section has been kept yet: reading goes on with the
 * group of the first #elif whose expression isn't 0, or that of the #else.
 * If kept isn't 0, one has, and the rest of the section is skipped, up to and
 * including its #endif; the expressions of its #elifs are not evaluated.
 *
 * Directives in a skipped group are not carried out, only recognized by name,
 * to pair each #elif, #else and #endif with its #if (C99 6.10.1). If the file
 * ends first, the #if is still open, which unexpanded_token reports.
 */
static void skip_group(struct pp *pp, int kept)
{
    struct token name;
    int depth = 0;      /* the #ifs opened in the group and not closed yet */

    while (skip_to_directive(&pp->sc)) {
        next_token(&pp->sc, &name);
        if (is_word(name, "if") || is_word(name, "ifdef") || is_word(name, "ifndef")) {
            depth++;
        } else if (depth > 0) {
            if (is_word(name, "endif"))
                depth--;
        } else if (is_word(name, "elif")) {
            next_group(pp, name);
            if (!kept && if_value(pp, name))
                return;
        } else if (is_word(name, "else")) {
            else_line(pp, name);
            if (!kept)
                return;
        } else if (is_word(name, "endif")) {
            endif(pp, name);
            return;
        }
    }
}

/*
 * if-section:
 *     '#' 'ifdef' identifier new-line group? elif-group* else-group? endif-line
 *     '#' 'ifndef' identifier new-line group? elif-group* else-group? endif-line
 *
 * The group is kept if the identifier is a macro's name, or for #ifndef if it
 * isn't. A group that is kept needs nothing more: it is read like any other
 * text, until its #elif, #else or #endif comes. With no identifier to ask
 * about, which is an error, it isn't.
 */
static void ifdef(struct pp *pp, struct token directive, int want_defined)
{
    struct token name;

    name = last_macro_name(pp, directive);
    if (pp->guard == GUARD_START) {     /* the file's first directive: an #ifndef, as directive saw to */
        pp->guard = GUARD_INSIDE;
        pp->guard_name = name;
        pp->guard_ifs = pp->nifs;
    }
    append(&pp->ifs, &pp->nifs, directive);
    if (name.len == 0 || is_defined(pp, name) != want_defined)
        skip_group(pp, 0);
}

/*
 * A value in an #if. C99 computes there in its widest types, intmax_t and
 * uintmax_t (6.10.1p3), which on every target chk knows are long long and
 * unsigned long long, of 64 bits; so does chk, on any machine. Both are kept
 * as unsigned long long, whose arithmetic wraps around where that of long long
 * could overflow: if is_unsigned is 0, the value is the long long with the
 * same bits.
 */
struct value {
    unsigned long long bits;
    int is_unsigned;
};

/* The expression of an #if or an #elif, its macros expanded, while it is evaluated. */
struct if_expr {
    struct pp *pp;
    struct token directive; /* if or elif, for errors */
    struct token *toks;     /* ends with a TOK_EOF, placed at the directive */
    int pos;                /* the next one to read */
    int unevaluated;        /* not 0 inside an operand that is parsed but not evaluated */
    int ntoks;
    int failed;             /* 1 after an error: only the end is left to read, and no other is reported */
};

/* After an error in e, go to its end: nothing there matches, so every eval function returns. */
static void if_fail(struct if_expr *e)
{
    e->failed = 1;
    e->pos = e->ntoks - 1;
}

/* Report that the next token of e isn't what should be there. */
static void if_expected(struct if_expr *e, const char *what)
{
    struct token t = e->toks[e->pos];

    if (e->failed)
        return;
    if (t.kind == TOK_EOF)
        pp_error(e->pp, t, "expected %s at the end of '#%.*s'", what, e->directive.len, e->directive.start);
    else
        pp_error(e->pp, t, "expected %s in '#%.*s', found '%.*s'", what, e->directive.len, e->directive.start, t.len,
            t.start);
    if_fail(e);
}

/* Consume the next token of e if it is of the given kind. */
static int if_accept(struct if_expr *e, enum token_kind kind)
{
    if (e->toks[e->pos].kind != kind)
        return 0;
    e->pos++;
    return 1;
}

static struct value new_value(unsigned long long bits, int is_unsigned)
{
    struct value v;

    v.bits = bits;
    v.is_unsigned = is_unsigned;
    return v;
}

/*
 * The result, with the given bits, of an operator that converts its operands
 * a and b to a common type: unsigned if either of them is.
 */
static struct value common_value(struct value a, struct value b, unsigned long long bits)
{
    return new_value(bits, a.is_unsigned || b.is_unsigned);
}

static int is_negative(struct value v)
{
    return !v.is_unsigned && (long long)v.bits < 0;
}

/*
 * The value of the integer constant t: decimal, octal or hex, or in GNU C
 * binary. It is unsigned if it has a u suffix, or if it is too large for a
 * long long.
 */
static struct value integer_value(struct pp *pp, struct token t)
{
    unsigned long long bits;

    errno = 0;
    if (t.start[0] == '0' && (t.start[1] == 'b' || t.start[1] == 'B'))     /* number_kind has checked it is GNU C */
        bits = strtoull(t.start + 2, NULL, 2);
    else
        bits = strtoull(t.start, NULL, 0);
    if (errno == ERANGE)
        pp_error(pp, t, "integer constant '%.*s' is too large", t.len, t.start);
    return new_value(bits, bits > LLONG_MAX || memchr(t.start, 'u', t.len) != NULL ||
        memchr(t.start, 'U', t.len) != NULL);
}

static struct value eval_conditional(struct if_expr *e);

/*
 * primary-expression:
 *     integer-constant
 *     character-constant
 *     identifier
 *     '(' conditional-expression ')'
 *
 * An identifier here is no macro, or it would have been expanded: it counts as
 * 0, and so does a keyword (C99 6.10.1).
 */
static struct value eval_primary(struct if_expr *e)
{
    struct token t = e->toks[e->pos];
    struct value value = new_value(0, 0);

    if (t.kind == TOK_PPNUMBER)     /* in #if, a pp-number must be a constant too */
        t.kind = number_kind(&t, e->pp->options->gnu);
    if (t.kind == TOK_FLOATCONST) {
        pp_error(e->pp, t, "floating constant '%.*s' in '#%.*s'", t.len, t.start, e->directive.len,
            e->directive.start);
        if_fail(e);
        return value;
    }
    if (t.kind == TOK_NUMBER) {
        value = integer_value(e->pp, t);
    } else if (t.kind == TOK_CHARCONST) {
        const struct target *target = e->pp->options->target;

        value = new_value(character_value(target, t), t.start[0] == 'L' && is_unsigned_kind(target->wchar_type));
    } else if (t.kind == TOK_LPAREN) {
        e->pos++;
        value = eval_conditional(e);
        if (e->toks[e->pos].kind != TOK_RPAREN)
            if_expected(e, "')'");
    } else if (!is_identifier(t)) {
        if_expected(e, "an expression");
    }
    if (!e->failed)     /* or it is at the end already */
        e->pos++;
    return value;
}

/*
 * unary-expression:
 *     ('+' | '-' | '~' | '!') unary-expression
 *     primary-expression
 *
 * The result has the type of the operand, but for '!', whose 0 or 1 is signed.
 */
static struct value eval_unary(struct if_expr *e)
{
    struct value value;

    switch (e->toks[e->pos].kind) {
    case TOK_PLUS:
        e->pos++;
        return eval_unary(e);
    case TOK_MINUS:
        e->pos++;
        value = eval_unary(e);
        return new_value(0 - value.bits, value.is_unsigned);
    case TOK_TILDE:
        e->pos++;
        value = eval_unary(e);
        return new_value(~value.bits, value.is_unsigned);
    case TOK_BANG:
        e->pos++;
        value = eval_unary(e);
        return new_value(!value.bits, 0);
    default:
        return eval_primary(e);
    }
}

/*
 * left / right or left % right, as op says. Dividing the smallest long long by -1
 * overflows, so a signed division by -1 is done as a negation, which wraps
 * around. Dividing by 0 is an error only where it is evaluated; elsewhere the
 * value is never used, but its type may be.
 */
static struct value divide(struct if_expr *e, struct token op, struct value left, struct value right)
{
    unsigned long long a = left.bits, b = right.bits;
    int quotient = op.kind == TOK_SLASH;

    if (b == 0) {
        if (!e->unevaluated && !e->failed) {
            pp_error(e->pp, op, "division by zero in '#%.*s'", e->directive.len, e->directive.start);
            if_fail(e);
        }
        return common_value(left, right, 0);
    }
    if (left.is_unsigned || right.is_unsigned)
        return new_value(quotient ? a / b : a % b, 1);
    if ((long long)b == -1)
        return new_value(quotient ? 0 - a : 0, 0);
    return new_value(quotient ? (long long)a / (long long)b : (long long)a % (long long)b, 0);
}

/*
 * multiplicative-expression:
 *     unary-expression (('*' | '/' | '%') unary-expression)*
 */
static struct value eval_multiplicative(struct if_expr *e)
{
    struct value value, right;
    struct token op;

    value = eval_unary(e);
    while (if_accept(e, TOK_STAR) || if_accept(e, TOK_SLASH) || if_accept(e, TOK_PERCENT)) {
        op = e->toks[e->pos - 1];
        right = eval_unary(e);
        if (op.kind == TOK_STAR)
            value = common_value(value, right, value.bits * right.bits);
        else
            value = divide(e, op, value, right);
    }
    return value;
}

/*
 * additive-expression:
 *     multiplicative-expression (('+' | '-') multiplicative-expression)*
 */
static struct value eval_additive(struct if_expr *e)
{
    struct value value, right;
    struct token op;

    value = eval_multiplicative(e);
    while (if_accept(e, TOK_PLUS) || if_accept(e, TOK_MINUS)) {
        op = e->toks[e->pos - 1];
        right = eval_multiplicative(e);
        value = common_value(value, right,
            op.kind == TOK_PLUS ? value.bits + right.bits : value.bits - right.bits);
    }
    return value;
}

/*
 * left << right or left >> right, as op says. The result has the type of left.
 * C doesn't define a shift by a negative count, whose bits make a huge one, or
 * by all the bits or more: every bit is shifted out. A '>>' of a negative number
 * shifts in copies of its sign bit, which C leaves to the implementation, so it
 * is done on the inverted bits.
 */
static struct value shift(struct token op, struct value left, struct value right)
{
    int invert = op.kind == TOK_SHR && is_negative(left);
    unsigned long long bits = invert ? ~left.bits : left.bits;

    if (right.bits >= sizeof(bits) * CHAR_BIT)
        bits = 0;
    else
        bits = op.kind == TOK_SHL ? bits << right.bits : bits >> right.bits;
    return new_value(invert ? ~bits : bits, left.is_unsigned);
}

/*
 * shift-expression:
 *     additive-expression (('<<' | '>>') additive-expression)*
 */
static struct value eval_shift(struct if_expr *e)
{
    struct value value;
    struct token op;

    value = eval_additive(e);
    while (if_accept(e, TOK_SHL) || if_accept(e, TOK_SHR)) {
        op = e->toks[e->pos - 1];
        value = shift(op, value, eval_additive(e));
    }
    return value;
}

/* Is a less than b? If either is unsigned, both are compared as such: -1 is the largest value there. */
static int is_less(struct value a, struct value b)
{
    if (a.is_unsigned || b.is_unsigned)
        return a.bits < b.bits;
    return (long long)a.bits < (long long)b.bits;
}

/*
 * relational-expression:
 *     shift-expression (('<' | '>' | '<=' | '>=') shift-expression)*
 *
 * The result, like that of the operators below that give 0 or 1, is signed.
 */
static struct value eval_relational(struct if_expr *e)
{
    struct value value;

    value = eval_shift(e);
    for (;;) {
        if (if_accept(e, TOK_LT))
            value = new_value(is_less(value, eval_shift(e)), 0);
        else if (if_accept(e, TOK_GT))
            value = new_value(is_less(eval_shift(e), value), 0);
        else if (if_accept(e, TOK_LE))
            value = new_value(!is_less(eval_shift(e), value), 0);
        else if (if_accept(e, TOK_GE))
            value = new_value(!is_less(value, eval_shift(e)), 0);
        else
            return value;
    }
}

/*
 * equality-expression:
 *     relational-expression (('==' | '!=') relational-expression)*
 */
static struct value eval_equality(struct if_expr *e)
{
    struct value value;

    value = eval_relational(e);
    for (;;) {
        if (if_accept(e, TOK_EQ))
            value = new_value(value.bits == eval_relational(e).bits, 0);
        else if (if_accept(e, TOK_NE))
            value = new_value(value.bits != eval_relational(e).bits, 0);
        else
            return value;
    }
}

/*
 * and-expression:
 *     equality-expression ('&' equality-expression)*
 */
static struct value eval_and(struct if_expr *e)
{
    struct value value, right;

    value = eval_equality(e);
    while (if_accept(e, TOK_AMP)) {
        right = eval_equality(e);
        value = common_value(value, right, value.bits & right.bits);
    }
    return value;
}

/*
 * exclusive-or-expression:
 *     and-expression ('^' and-expression)*
 */
static struct value eval_exclusive_or(struct if_expr *e)
{
    struct value value, right;

    value = eval_and(e);
    while (if_accept(e, TOK_CARET)) {
        right = eval_and(e);
        value = common_value(value, right, value.bits ^ right.bits);
    }
    return value;
}

/*
 * inclusive-or-expression:
 *     exclusive-or-expression ('|' exclusive-or-expression)*
 */
static struct value eval_inclusive_or(struct if_expr *e)
{
    struct value value, right;

    value = eval_exclusive_or(e);
    while (if_accept(e, TOK_PIPE)) {
        right = eval_exclusive_or(e);
        value = common_value(value, right, value.bits | right.bits);
    }
    return value;
}

/*
 * logical-and-expression:
 *     inclusive-or-expression ('&&' inclusive-or-expression)*
 *
 * Once the left side is 0, so is the result, and the right side is not
 * evaluated: 0 && 1 / 0 is fine. It must still be an expression.
 */
static struct value eval_logical_and(struct if_expr *e)
{
    struct value value, right;
    int decided;

    value = eval_inclusive_or(e);
    while (if_accept(e, TOK_ANDAND)) {
        decided = value.bits == 0;
        e->unevaluated += decided;
        right = eval_inclusive_or(e);
        e->unevaluated -= decided;
        value = new_value(value.bits && right.bits, 0);
    }
    return value;
}

/*
 * logical-or-expression:
 *     logical-and-expression ('||' logical-and-expression)*
 *
 * As for '&&', but it is a left side other than 0 that decides.
 */
static struct value eval_logical_or(struct if_expr *e)
{
    struct value value, right;
    int decided;

    value = eval_logical_and(e);
    while (if_accept(e, TOK_OROR)) {
        decided = value.bits != 0;
        e->unevaluated += decided;
        right = eval_logical_and(e);
        e->unevaluated -= decided;
        value = new_value(value.bits || right.bits, 0);
    }
    return value;
}

/*
 * conditional-expression:
 *     logical-or-expression ('?' conditional-expression ':' conditional-expression)?
 *
 * Only the operand that is chosen is evaluated, but the type of the result
 * depends on both: (1 ? -1 : 0u) is unsigned. C has any expression between the
 * '?' and the ':', but all that adds is assignment and the comma, which a
 * constant expression can't have.
 */
static struct value eval_conditional(struct if_expr *e)
{
    struct value cond, yes, no;
    int chosen;

    cond = eval_logical_or(e);
    if (!if_accept(e, TOK_QUESTION))
        return cond;
    chosen = cond.bits != 0;
    e->unevaluated += !chosen;
    yes = eval_conditional(e);
    e->unevaluated -= !chosen;
    if (!if_accept(e, TOK_COLON))
        if_expected(e, "':'");
    e->unevaluated += chosen;
    no = eval_conditional(e);
    e->unevaluated -= chosen;
    return common_value(yes, no, chosen ? yes.bits : no.bits);
}

/*
 * defined-expression:
 *     'defined' identifier
 *     'defined' '(' identifier ')'
 *
 * Replace each use of defined in the n tokens of an #if line by 1 if the
 * name is a macro's, or by 0, as if it were that number. It comes before the
 * line is expanded, or the name would be replaced by its macro. Returns how
 * many tokens are left, or -1 after an error.
 */
static int replace_defined(struct pp *pp, struct token *toks, int n)
{
    struct token result, name;
    int i = 0, out = 0, paren;

    while (i < n) {
        if (!is_word(toks[i], "defined")) {
            toks[out++] = toks[i++];
            continue;
        }
        result = toks[i++];
        paren = i < n && toks[i].kind == TOK_LPAREN;
        i += paren;
        if (i == n || !is_identifier(toks[i])) {
            pp_error(pp, i < n ? toks[i] : result, "expected a macro name after 'defined'");
            return -1;
        }
        name = toks[i++];
        if (paren && (i == n || toks[i].kind != TOK_RPAREN)) {
            pp_error(pp, i < n ? toks[i] : name, "expected ')' after 'defined(%.*s'", name.len, name.start);
            return -1;
        }
        i += paren;
        result.kind = TOK_NUMBER;
        result.name = 0;
        result.start = is_defined(pp, name) ? "1" : "0";
        result.len = 1;
        toks[out++] = result;
    }
    return out;
}

/* The tokens on the rest of a directive's line, as written, in *line and *n. */
static void rest_of_line(struct pp *pp, struct token **line, int *n)
{
    struct token t;

    *line = NULL;
    *n = 0;
    while (!at_line_end(&pp->sc)) {
        next_token(&pp->sc, &t);
        reject_va_args(pp, t);
        append(line, n, t);
    }
}

/*
 * The value of the expression of an #if or an #elif, on the rest of the line:
 * 1 if it isn't 0, else 0. The line, its uses of defined replaced, is expanded
 * on its own, as an argument is, and then evaluated. After an error, it is 0.
 */
static int if_value(struct pp *pp, struct token directive)
{
    struct if_expr e;
    struct token *line;
    struct token t;
    int nline, before = error_count();
    struct value value;

    rest_of_line(pp, &line, &nline);
    e.pp = pp;
    e.directive = directive;
    e.pos = 0;
    e.unevaluated = 0;
    e.failed = 0;
    nline = replace_defined(pp, line, nline);
    if (nline < 0)
        return 0;
    expand_argument(pp, line, nline, &e.toks, &e.ntoks);
    if (error_count() != before)
        return 0;
    t = directive;
    t.kind = TOK_EOF;
    t.name = 0;
    t.start = "";
    t.len = 0;
    append(&e.toks, &e.ntoks, t);
    value = eval_conditional(&e);
    if (e.toks[e.pos].kind != TOK_EOF)
        if_expected(&e, "an operator");
    return !e.failed && value.bits != 0;
}

/*
 * if-section:
 *     '#' 'if' conditional-expression new-line group? elif-group* else-group? endif-line
 *
 * The group is kept if the expression isn't 0.
 */
static void if_line(struct pp *pp, struct token directive)
{
    int value;

    value = if_value(pp, directive);
    append(&pp->ifs, &pp->nifs, directive);
    if (!value)
        skip_group(pp, 0);
}

/* How deep #include may nest: a file that includes itself would never end. */
#define MAX_INCLUDES 200

/*
 * Read the file named by the len characters of name in the directory whose
 * path is the first dirlen characters of dir, with a '/' added if they don't
 * end with one. An absolute name is read as it is. Returns its text, and its
 * path in *path, kept for good as the file of the tokens read from there; or
 * NULL, with errno set, if it can't be opened. If guarded isn't NULL, a
 * guarded header whose macro is defined isn't read, nor a file that had a
 * #pragma once: NULL, with *guarded 1.
 * A path found to have no file isn't tried again: files don't come and go
 * while chk runs, and the kernel's headers try a dozen directories each.
 */
static char *read_in(struct pp *pp, const char *dir, size_t dirlen, const char *name, size_t len, char **path,
    int *guarded)
{
    int slash, saved;
    char *src;
    struct known_path *k;

    if (name[0] == '/')
        dirlen = 0;
    slash = dirlen > 0 && dir[dirlen - 1] != '/';
    *path = grow(NULL, dirlen + slash + len + 1);
    memcpy(*path, dir, dirlen);
    if (slash)
        (*path)[dirlen] = '/';
    memcpy(*path + dirlen + slash, name, len);
    (*path)[dirlen + slash + len] = '\0';
    k = known_path(pp, *path, 0);
    if (k != NULL && k->missing) {
        free(*path);
        errno = ENOENT;
        return NULL;
    }
    if (guarded != NULL && k != NULL && k->guard.len > 0 && is_defined(pp, k->guard)) {
        free(*path);
        *guarded = 1;
        return NULL;
    }
    if (guarded != NULL && is_once(pp, *path)) {    /* which may keep *path */
        *guarded = 1;
        return NULL;
    }
    src = read_file(*path);
    if (src == NULL) {
        saved = errno;
        if (saved == ENOENT)
            known_path(pp, *path, 1)->missing = 1;  /* which keeps *path */
        else
            free(*path);
        errno = saved;
    }
    return src;
}

/*
 * Go on reading src, the text of the file at path, found in the -I directory
 * numbered dir (or -1), until its end, then the file being read, from where it
 * stopped.
 */
static void enter_file(struct pp *pp, char *path, char *src, int dir)
{
    struct include *inc;

    pp->includes = grow(pp->includes, (pp->nincludes + 1) * sizeof(*pp->includes));
    inc = &pp->includes[pp->nincludes++];
    inc->sc = pp->sc;
    inc->path = pp->path;
    inc->dir = pp->dir;
    inc->nifs = pp->nifs;
    inc->guard = pp->guard;
    inc->guard_name = pp->guard_name;
    inc->guard_ifs = pp->guard_ifs;
    pp->guard = GUARD_START;
    scanner_init(&pp->sc, path, src);
    pp->sc.gnu = pp->options->gnu;
    pp->path = path;
    pp->dir = dir;
}

/*
 * The header name of an #include whose line, from its token first on, is no
 * header name as written (C99 6.10.2p4): the line is macro-expanded, as an
 * argument is, and must then be a string in quotes, alone, or tokens from a
 * '<' to a '>', which name the file as their spellings do, a space between
 * two that had space between them, as GCC has it. Its length is 0 after an
 * error.
 */
static struct token computed_header_name(struct pp *pp, struct token directive, struct token first)
{
    struct token *line = NULL, *toks, t;
    int nline = 0, ntoks, i;
    size_t len = 0;
    char *text;

    append(&line, &nline, first);
    while (!at_line_end(&pp->sc)) {
        next_token(&pp->sc, &t);
        reject_va_args(pp, t);
        append(&line, &nline, t);
    }
    expand_argument(pp, line, nline, &toks, &ntoks);
    if (ntoks == 1 && toks[0].kind == TOK_STRING && toks[0].start[0] == '"')
        return toks[0];
    if (ntoks < 2 || toks[0].kind != TOK_LT || toks[ntoks - 1].kind != TOK_GT) {
        t = ntoks > 0 ? toks[0] : first;
        pp_error(pp, t, "expected \"file\" or <file> after '#%.*s', found '%.*s'", directive.len, directive.start,
            t.len, t.start);
        t.len = 0;
        return t;
    }
    for (i = 0; i < ntoks; i++)
        len += toks[i].len + 1;
    text = alloc(len + 1);      /* the header name's text lives on, as a file's does */
    len = 0;
    for (i = 0; i < ntoks; i++) {
        if (i > 1 && i < ntoks - 1 && toks[i].space)
            text[len++] = ' ';
        memcpy(text + len, toks[i].start, toks[i].len);
        len += toks[i].len;
    }
    t = toks[0];
    t.kind = TOK_HEADER_NAME;
    t.start = text;
    t.len = (int)len;
    return t;
}

/*
 * control-line:
 *     '#' 'include' header-name new-line
 *
 * header-name:
 *     '<' h-char+ '>'
 *     '"' q-char+ '"'
 *
 * Read the file the header name names, as if it were where the line is, and
 * then the rest of this one (C99 6.10.2). A "file" is looked for next to the
 * file being read, and then, like a <file>, in the directories of -I options,
 * in order. Its text is kept for good: the tokens point into it. An
 * if-section must end in the file it starts in. A guarded header whose
 * macro is defined is passed over, as it would add nothing: it isn't read.
 * So is a file that had a #pragma once: see pragma_once.
 *
 * control-line:
 *     '#' 'include_next' header-name new-line
 *
 * #include_next, a GCC extension, is the same but for where it looks: in the
 * -I directories after the one the file being read was found in, or in all
 * of them if it wasn't found in one, and never next to it. So a header can
 * stand in front of another of the same name, as GCC's <limits.h> does before
 * the C library's, and include it. next says which of the two directive is.
 *
 * control-line:
 *     '#' 'include' pp-tokens new-line
 *
 * Any other line is macro-expanded, and must then be one of the two forms
 * (C99 6.10.2p4), as the kernel's #include TRACE_INCLUDE(TRACE_INCLUDE_FILE)
 * is: see computed_header_name.
 *
 * chk stops at a file it can't open, as GCC does: what the file declares would
 * be missing, and the errors that follow from it would hide any real one.
 */
static void include(struct pp *pp, struct token directive, int next)
{
    struct token name;
    const char *from = pp->path, *slash = strrchr(from, '/');
    char *path, *src;
    int i, dir = -1, guarded = 0, before = error_count();

    if (at_line_end(&pp->sc)) {
        pp_error(pp, directive, "'#%.*s' needs a file name", directive.len, directive.start);
        return;
    }
    name = next_header_name(&pp->sc);
    if (error_count() != before) {      /* a '"' or a '<' that nothing closes */
        skip_line(&pp->sc);
        return;
    }
    if (name.kind == TOK_HEADER_NAME || (name.kind == TOK_STRING && name.start[0] == '"'))
        check_line_end(pp, directive);
    else
        name = computed_header_name(pp, directive, name);
    if (name.len == 0)
        return;
    if (name.len == 2) {
        pp_error(pp, name, "empty file name in '#%.*s'", directive.len, directive.start);
        return;
    }
    if (pp->nincludes == MAX_INCLUDES) {
        pp_error(pp, directive, "'#include' nested more than %d deep", MAX_INCLUDES);
        exit(1);
    }
    src = NULL;
    errno = ENOENT;     /* if there is nowhere to look */
    if (name.kind == TOK_STRING && !next)
        src = read_in(pp, from, slash != NULL ? (size_t)(slash - from + 1) : 0, name.start + 1, name.len - 2, &path,
            &guarded);
    for (i = next ? pp->dir + 1 : 0; src == NULL && !guarded && pp->options->include_dirs[i] != NULL; i++) {
        src = read_in(pp, pp->options->include_dirs[i], strlen(pp->options->include_dirs[i]), name.start + 1,
            name.len - 2, &path, &guarded);
        dir = i;
    }
    if (guarded)
        return;
    if (src == NULL) {
        pp_error(pp, name, "can't open %.*s: %s", name.len, name.start, strerror(errno));
        exit(1);
    }
    enter_file(pp, path, src, dir);
}

/*
 * Read the file of a -include option, name, as if an #include "name" stood
 * before the first line of the file being read, as GCC does: it is looked for
 * from the directory chk runs in, then in the -I directories.
 */
static void force_include(struct pp *pp, const char *name)
{
    struct token where;
    char *path, *src;
    int i, dir = -1;

    errno = ENOENT;
    src = read_in(pp, "", 0, name, strlen(name), &path, NULL);
    for (i = 0; src == NULL && pp->options->include_dirs[i] != NULL; i++) {
        src = read_in(pp, pp->options->include_dirs[i], strlen(pp->options->include_dirs[i]), name, strlen(name), &path,
            NULL);
        dir = i;
    }
    if (src == NULL) {
        memset(&where, 0, sizeof(where));
        where.file = "<command line>";
        where.line = 1;
        where.col = 1;
        pp_error(pp, where, "can't open \"%s\" of -include: %s", name, strerror(errno));
        exit(1);
    }
    enter_file(pp, path, src, dir);
}

/*
 * control-line:
 *     '#' 'line' digit-sequence string-literal? new-line
 *
 * Make the next line the one numbered by the digits, and of the file the
 * string names, if there is one (C99 6.10.4). That is what __LINE__, __FILE__
 * and errors give from then on, until the end of the file. The line is
 * macro-expanded first, as an argument is. The digits are decimal, even with
 * a 0 first, and the number must be from 1 to 2147483647. The real path stays,
 * for #include to look next to.
 */
static void line_directive(struct pp *pp, struct token directive)
{
    struct token *line, *toks, t;
    int nline, ntoks, i;
    unsigned long number = 0;
    char *name;

    rest_of_line(pp, &line, &nline);
    expand_argument(pp, line, nline, &toks, &ntoks);
    if (ntoks == 0) {
        pp_error(pp, directive, "'#line' needs a line number");
        return;
    }
    t = toks[0];
    for (i = 0; i < t.len; i++) {
        if (!isdigit((unsigned char)t.start[i])) {
            pp_error(pp, t, "expected a line number after '#line', found '%.*s'", t.len, t.start);
            return;
        }
        if (number <= 2147483647UL)
            number = number * 10 + (t.start[i] - '0');
    }
    if (number == 0 || number > 2147483647UL) {
        pp_error(pp, t, "the line number in '#line' must be from 1 to 2147483647, not %.*s", t.len, t.start);
        return;
    }
    if (ntoks > 1) {
        t = toks[1];
        if (t.kind != TOK_STRING || t.start[0] != '"') {
            pp_error(pp, t, "expected a file name in quotes after the line number, found '%.*s'", t.len, t.start);
            return;
        }
        if (t.len < 2)
            return;     /* a '"' alone, which the scanner has reported */
        name = grow(NULL, t.len - 1);
        memcpy(name, t.start + 1, t.len - 2);
        name[t.len - 2] = '\0';
        pp->sc.filename = name;     /* kept for good, as the file of the tokens read from here */
    }
    if (ntoks > 2)
        pp_error(pp, toks[2], "extra tokens after '#line'");
    pp->sc.line = (int)number - 1;  /* the newline that ends this line counts one */
}

/* The alignment the token t of a #pragma pack gives, 1, 2, 4, 8 or 16; or 0 if it gives none of them. */
static int pack_value(struct token t)
{
    static const char *const values[] = { "1", "2", "4", "8", "16" };
    size_t i;

    for (i = 0; i < ARRAY_SIZE(values); i++) {
        if (t.kind == TOK_PPNUMBER && is_word(t, values[i]))
            return atoi(values[i]);
    }
    return 0;
}

/*
 * pack-pragma:
 *     'pack' '(' ')'
 *     'pack' '(' n ')'
 *     'pack' '(' 'push' (',' n)? ')'
 *     'pack' '(' 'pop' ')'
 *
 * GCC's #pragma pack, which the kernel's ACPI and Hyper-V headers use: no
 * member of a struct defined after it is aligned to more than n, 1, 2, 4, 8
 * or 16, until another says otherwise; pack() stops it. push saves the value
 * in effect first, which pop gives back. The parser keeps the value in effect
 * at a struct's body (see parse_tag_specifier). A form GCC doesn't know, it
 * warns about and ignores, and so does chk, silently. line holds the n tokens
 * after the pragma's name, pack.
 */
static void pragma_pack(struct pp *pp, const struct token *line, int n)
{
    const struct token *arg = line + 1;
    int nargs = n - 2;

    if (n < 2 || line[0].kind != TOK_LPAREN || line[n - 1].kind != TOK_RPAREN)
        return;
    if (nargs == 0) {
        pp->pack = 0;
    } else if (nargs == 1 && is_word(arg[0], "pop")) {
        if (pp->npacks > 0)
            pp->pack = pp->packs[--pp->npacks];
    } else if (is_word(arg[0], "push") && (nargs == 1 || (nargs == 3 && arg[1].kind == TOK_COMMA &&
        pack_value(arg[2]) != 0))) {
        if (may_be_full(pp->npacks))
            pp->packs = grow(pp->packs, (pp->npacks > 0 ? 2 * pp->npacks : 1) * sizeof(*pp->packs));
        pp->packs[pp->npacks++] = pp->pack;
        if (nargs == 3)
            pp->pack = pack_value(arg[2]);
    } else if (nargs == 1 && pack_value(arg[0]) != 0) {
        pp->pack = pack_value(arg[0]);
    }
}

/*
 * control-line:
 *     '#' 'pragma' pp-tokens? new-line
 *
 * Ask for something the implementation may know how to do (C99 6.10.6).
 * One it doesn't know is ignored. chk knows once (see pragma_once) and GCC's
 * pack (see pragma_pack), which changes the layout of structs, but not even
 * the standard #pragma STDC FP_CONTRACT and its kind, which are about computing with
 * floating point, and chk computes nothing. The line must still be tokens,
 * which are not expanded: GCC doesn't expand those of pack either.
 */
static void pragma(struct pp *pp)
{
    struct token *line;
    int nline;

    rest_of_line(pp, &line, &nline);
    if (nline > 0 && is_word(line[0], "pack"))
        pragma_pack(pp, line + 1, nline - 1);
    else if (nline > 0 && is_word(line[0], "once"))
        pragma_once(pp);
    free(line);
}

/*
 * control-line:
 *     '#' 'error' pp-tokens? new-line
 *
 * An error, with the tokens of the line as the message (C99 6.10.5): as written,
 * not expanded, with one space where there was whitespace between two.
 */
static void error_line(struct pp *pp, struct token directive)
{
    struct token t;
    char *text = NULL;
    size_t len = 0;
    int i;

    while (!at_line_end(&pp->sc)) {
        next_token(&pp->sc, &t);
        if (len == 0 || t.space)
            append_char(&text, &len, ' ');
        for (i = 0; i < t.len; i++)
            append_char(&text, &len, t.start[i]);
    }
    append_char(&text, &len, '\0');
    pp_error(pp, directive, "#error%s", text);
}

/*
 * control-line:
 *     '#' new-line
 *     '#' 'define' ...
 *     '#' 'undef' ...
 *     '#' 'include' ...
 *     '#' 'include_next' ...
 *     '#' 'line' ...
 *     '#' 'error' ...
 *     '#' 'pragma' ...
 *
 * if-section:
 *     '#' 'if' ...
 *     '#' 'ifdef' ...
 *     '#' 'ifndef' ...
 *
 * elif-group:
 *     '#' 'elif' ...
 *
 * else-group:
 *     '#' 'else' ...
 *
 * endif-line:
 *     '#' 'endif' ...
 *
 * A directive is a line that starts with a '#' (C99 6.10). The '#' has been
 * read. A '#' alone on its line is the null directive, which does nothing.
 * Any other word after the '#' is not a directive chk knows.
 */
static void directive(struct pp *pp)
{
    struct token name;

    if (at_line_end(&pp->sc)) {
        if (pp->guard != GUARD_INSIDE)
            pp->guard = GUARD_NONE;     /* a '#' alone, outside the #ifndef that might guard the file */
        return;
    }
    next_token(&pp->sc, &name);
    if (pp->guard == GUARD_AFTER || (pp->guard == GUARD_START && !is_word(name, "ifndef")))
        pp->guard = GUARD_NONE;     /* a directive outside the #ifndef that might guard the file */
    if (is_word(name, "define"))
        define(pp, name);
    else if (is_word(name, "undef"))
        undef(pp, name);
    else if (is_word(name, "include"))
        include(pp, name, 0);
    else if (is_word(name, "include_next"))
        include(pp, name, 1);
    else if (is_word(name, "line"))
        line_directive(pp, name);
    else if (is_word(name, "error"))
        error_line(pp, name);
    else if (is_word(name, "pragma"))
        pragma(pp);
    else if (is_word(name, "if"))
        if_line(pp, name);
    else if (is_word(name, "ifdef"))
        ifdef(pp, name, 1);
    else if (is_word(name, "ifndef"))
        ifdef(pp, name, 0);
    else if (is_word(name, "elif")) {
        if (next_group(pp, name))   /* a group before it was kept, so neither its own nor any after it is */
            skip_group(pp, 1);
    } else if (is_word(name, "else")) {
        if (else_line(pp, name))    /* a group before it was kept, so its own is not */
            skip_group(pp, 1);
    } else if (is_word(name, "endif")) {
        endif(pp, name);
    } else {
        pp_error(pp, name, "invalid preprocessing directive '#%.*s'", name.len, name.start);
        skip_line(&pp->sc);
    }
}

/*
 * Is macro m being expanded, so that its name is not expanded again? That
 * holds inside its body, and inside any expansion its body led to, which is
 * how #define x x + 1 ends after one round (C99 6.10.3.4).
 */
static int is_expanding(struct pp *pp, struct macro *m)
{
    struct expansion *e;

    for (e = pp->expanding; e != NULL; e = e->next) {
        if (e->macro == m)
            return 1;
    }
    return 0;
}

/* Read the n tokens toks before anything else: the expansion of m, or an argument if m is NULL. */
static struct expansion *push_expansion(struct pp *pp, struct macro *m, struct token *toks, int n)
{
    struct expansion *e;

    e = grow(NULL, sizeof(*e));
    e->macro = m;
    e->toks = toks;
    e->ntoks = n;
    e->pos = 0;
    e->next = pp->expanding;
    pp->expanding = e;
    return e;
}

/* The token that ends an argument being expanded on its own: see expand_argument. */
static struct token end_of_argument(void)
{
    struct token t;

    memset(&t, 0, sizeof(t));
    t.kind = TOK_EOF;
    t.start = "";
    return t;
}

/*
 * The next token, before macro expansion: a token put back, or one from the
 * innermost expansion in progress, or from the file. An expansion that is
 * used up ends here, not when its last token is read, so that while that
 * token is looked at, the macro still counts as being expanded. An argument's
 * expansion doesn't end here but gives an end of file, for expand_argument to
 * stop at. A '#' that starts a line in the file begins a directive, which is
 * carried out and makes no token; a '#' anywhere else is an ordinary token,
 * for the parser to reject. At the end of an included file, reading goes on
 * in the file that included it.
 */
static void unexpanded_token(struct pp *pp, struct token *t)
{
    struct expansion *e;

    if (pp->has_peeked) {
        pp->has_peeked = 0;
        *t = pp->peeked;
        return;
    }
    for (;;) {
        e = pp->expanding;
        if (e != NULL && e->pos == e->ntoks) {
            if (e->macro == NULL) {
                *t = end_of_argument();
                return;
            }
            pp->expanding = e->next;
            free(e->toks);      /* its tokens have been handed on, as copies */
            free(e);
            continue;
        }
        if (e != NULL) {
            if (e->toks != NULL) {
                *t = e->toks[e->pos++];
                return;
            }
            *t = e->macro->body[e->pos];
            t->file = e->name.file;
            t->line = e->name.line;
            t->col = e->name.col;
            t->bol = e->pos == 0 && e->name.bol;
            if (e->pos == 0)
                t->space = e->name.space;
            e->pos++;
            return;
        }
        next_token(&pp->sc, t);
        if (t->kind == TOK_EOF && pp->nifs > outer_ifs(pp)) {
            pp_error(pp, pp->ifs[pp->nifs - 1], "'#%.*s' without '#endif'", pp->ifs[pp->nifs - 1].len,
                pp->ifs[pp->nifs - 1].start);
            pp->nifs = outer_ifs(pp);
        }
        if (t->kind == TOK_EOF && pp->nincludes > 0) {
            if (pp->guard == GUARD_AFTER)
                remember_guard(pp);
            pp->nincludes--;
            pp->sc = pp->includes[pp->nincludes].sc;
            pp->path = pp->includes[pp->nincludes].path;
            pp->dir = pp->includes[pp->nincludes].dir;
            pp->guard = pp->includes[pp->nincludes].guard;
            pp->guard_name = pp->includes[pp->nincludes].guard_name;
            pp->guard_ifs = pp->includes[pp->nincludes].guard_ifs;
            continue;
        }
        if (t->kind != TOK_HASH || !t->bol) {
            if (pp->guard != GUARD_INSIDE && t->kind != TOK_EOF)
                pp->guard = GUARD_NONE;     /* a token outside the #ifndef that might guard the file */
            reject_va_args(pp, *t);
            return;
        }
        directive(pp);
    }
}

/*
 * Is the next token a '('? The name of a function-like macro is a call only
 * if one follows, perhaps on a later line; otherwise the name is left alone.
 * Consume the '(' and put any other token back.
 */
static int take_lparen(struct pp *pp)
{
    unexpanded_token(pp, &pp->peeked);
    if (pp->peeked.kind == TOK_LPAREN)
        return 1;
    pp->has_peeked = 1;
    return 0;
}

/* The arguments of a call: one list of tokens each. */
struct args {
    struct token **toks;
    int *ntoks;
    int n;
    int left_out;   /* 1 if a variadic macro's '...' got no argument at all, as GNU C allows */
};

/* Free the arguments of a call once its expansion is made: it holds copies of what it needs. */
static void free_args(struct args *a)
{
    int i;

    for (i = 0; i < a->n; i++)
        free(a->toks[i]);
    free(a->toks);
    free(a->ntoks);
}

/*
 * The arguments of a call to m, after its '(', up to and including the ')'.
 * They are split at the commas outside any inner parentheses, so f((a, b))
 * has one argument. A call may go on over several lines. A macro with no
 * parameters takes f(), which has one empty argument: that counts as none.
 *
 * The last parameter of a variadic macro takes the rest of the call, commas
 * included. The rest may be empty, f(1, ) or f() if '...' is the only
 * parameter, but with f(a, ...) the call f(1) is an argument short: C99 wants
 * the comma. GNU C doesn't, and the '...' then takes an empty argument, which
 * was left out: see expand for what ', ##' does with that.
 *
 * Returns 0 if there are too many arguments or too few, which is reported. A
 * call with no ')' takes the rest of the file, so chk stops there; but not
 * at one in an argument or a directive, whose end is its own.
 */
static int collect_args(struct pp *pp, struct macro *m, struct token name, struct args *a)
{
    struct token t;
    int depth = 0, least;

    a->toks = grow(NULL, sizeof(*a->toks));
    a->ntoks = grow(NULL, sizeof(*a->ntoks));
    a->toks[0] = NULL;
    a->ntoks[0] = 0;
    a->n = 1;
    a->left_out = 0;
    for (;;) {
        unexpanded_token(pp, &t);
        if (t.kind == TOK_EOF) {
            pp_error(pp, name, "unterminated call to macro '%.*s'", name.len, name.start);
            if (pp->expanding == NULL)
                exit(1);
            return 0;
        }
        if (t.kind == TOK_RPAREN && depth == 0)
            break;
        if (t.kind == TOK_COMMA && depth == 0 && !(m->is_variadic && a->n == m->nparams)) {
            a->toks = grow(a->toks, (a->n + 1) * sizeof(*a->toks));
            a->ntoks = grow(a->ntoks, (a->n + 1) * sizeof(*a->ntoks));
            a->toks[a->n] = NULL;
            a->ntoks[a->n] = 0;
            a->n++;
            continue;
        }
        if (t.kind == TOK_LPAREN)
            depth++;
        else if (t.kind == TOK_RPAREN)
            depth--;
        append(&a->toks[a->n - 1], &a->ntoks[a->n - 1], t);
    }
    if (m->nparams == 0 && a->n == 1 && a->ntoks[0] == 0)
        a->n = 0;
    if (pp->options->gnu && m->is_variadic && a->n == m->nparams - 1) {
        a->toks = grow(a->toks, (a->n + 1) * sizeof(*a->toks));
        a->ntoks = grow(a->ntoks, (a->n + 1) * sizeof(*a->ntoks));
        a->toks[a->n] = NULL;
        a->ntoks[a->n] = 0;
        a->n++;
        a->left_out = 1;
    }
    least = m->nparams - (pp->options->gnu && m->is_variadic);    /* GNU C needs no argument for '...' */
    if (a->n != m->nparams)
        pp_error(pp, name, "macro '%.*s' takes %s%d argument%s, but %d %s given", name.len, name.start,
            m->is_variadic ? "at least " : "", least, least == 1 ? "" : "s", a->n, a->n == 1 ? "was" : "were");
    return a->n == m->nparams;
}

/*
 * An argument, macro-expanded completely and on its own before it goes into
 * the body (C99 6.10.3.1): as if it were the rest of the file, but stopping at
 * its end. A function-like macro's name at its end is no call, even if the body
 * puts a '(' after it; the rescan of the body sees that.
 */
static void expand_argument(struct pp *pp, struct token *toks, int n, struct token **out, int *nout)
{
    struct expansion *e;
    struct token t;

    *out = NULL;
    *nout = 0;
    e = push_expansion(pp, NULL, toks, n);
    for (;;) {
        pp_next_token(pp, &t);
        if (t.kind == TOK_EOF && pp->expanding == e)
            break;
        append(out, nout, t);
    }
    pp->expanding = e->next;
    free(e);    /* but not toks, which are the caller's */
}

/*
 * The '#' operator (C99 6.10.3.2): a string literal that spells the n tokens
 * of an argument as written, not expanded. Whitespace between two of them
 * becomes one space, and whitespace around them is dropped. Inside a string
 * or character constant, a '"' or a '\' gets a '\' before it, so that the
 * literal spells it: the argument "a\n" becomes "\"a\\n\"". The token
 * takes the flags of the '#'.
 */
static struct token stringify(struct token hash, struct token *toks, int n)
{
    struct token t;
    char *buf = NULL;
    size_t len = 0;
    int i, j, quoted;
    char c;

    append_char(&buf, &len, '"');
    for (i = 0; i < n; i++) {
        if (i > 0 && toks[i].space)
            append_char(&buf, &len, ' ');
        quoted = toks[i].kind == TOK_STRING || toks[i].kind == TOK_CHARCONST;
        for (j = 0; j < toks[i].len; j++) {
            c = toks[i].start[j];
            if (quoted && (c == '"' || c == '\\'))
                append_char(&buf, &len, '\\');
            append_char(&buf, &len, c);
        }
    }
    append_char(&buf, &len, '"');
    t = hash;
    t.kind = TOK_STRING;
    t.start = buf;
    t.len = (int)len;
    t.noexpand = 0;
    return t;
}

/*
 * The '##' operator (C99 6.10.3.3): one token spelled by the text of left and
 * then right, which is scanned again, so that un ## signed is a keyword. It
 * must be exactly one token: + ## + is, + ## - isn't. The token takes the
 * flags of left. An error is reported at name, the use of the macro, and the
 * token is then left.
 */
static struct token paste(struct pp *pp, struct token name, struct token left, struct token right)
{
    struct scanner sc;
    struct token t;
    char *text;
    int len = left.len + right.len, before = error_count();

    text = grow(NULL, len + 1);
    memcpy(text, left.start, left.len);
    memcpy(text + left.len, right.start, right.len);
    text[len] = '\0';
    scanner_init(&sc, name.file, text);
    sc.origin = &name;
    sc.gnu = pp->options->gnu;
    t.len = 0;
    if (left.kind != TOK_SLASH || right.start[0] != '*')    /* not the start of a comment */
        next_token(&sc, &t);
    if (t.len != len && error_count() == before)    /* the scanner may have said what is wrong with it */
        pp_error(pp, name, "pasting '%.*s' and '%.*s' doesn't make a valid token", left.len, left.start,
            right.len, right.start);
    if (error_count() != before)
        return left;
    t.bol = left.bol;
    t.space = left.space;
    return t;
}

/*
 * In GNU C, is the '##' before m's body token i the one of ', ## args', where
 * the right side is the parameter p, the last of a variadic macro, and the
 * left side a ',' written in the body? See expand.
 */
static int is_gnu_comma(struct pp *pp, struct macro *m, int i, int p)
{
    return pp->options->gnu && m->is_variadic && p == m->nparams - 1 && i >= 2 && m->body[i - 2].kind == TOK_COMMA;
}

/*
 * Expand m, whose name is the token name, and whose arguments are a (NULL for
 * an object-like macro): its body is read next, with the operators carried
 * out and each parameter replaced by its argument. The argument is expanded
 * first, but not next to a '#' or a '##', which take it as written. It is
 * expanded once, when first needed, so maybe not at all.
 *
 * A '##' joins the last token on its left to the first on its right. An empty
 * argument next to it leaves the other side as it is, and x a ## b must not
 * join x to b when a is empty: start is where the left side begins in toks,
 * so there is something to join only if toks has grown since. In GNU C, a
 * '##' between a ',' of the body and a variadic macro's last parameter joins
 * nothing: if the '...' got no argument at all, or it is the macro's only
 * parameter and got an empty one, the comma goes, and otherwise the argument
 * follows it, so f(fmt, ...) g(fmt, ## __VA_ARGS__) takes f(1) as well as
 * f(1, 2), and m(...) "x", ## __VA_ARGS__ makes m() just "x", as GCC does
 * (it keeps the comma in f(1,), whose empty argument is written). Only a '##' in
 * the body is an operator: one that comes from an argument, or that # ## #
 * makes, is an ordinary token.
 *
 * The tokens are placed where the name was, so an error in them points at the
 * use of the macro. The first takes the name's flags, so -E prints the
 * expansion where the name was, and an argument takes its parameter's space.
 * An empty expansion hands the name's flags to whichever token comes next.
 */
static void expand(struct pp *pp, struct macro *m, struct token name, struct args *a)
{
    struct token *toks = NULL;
    struct token **expanded = NULL;     /* each argument once expanded */
    int *nexpanded = NULL;              /* its length, or -1 until then */
    struct token one, *part;            /* what the current body token is replaced by */
    int npart;
    int start = 0;
    int space = 0;                      /* the space before what starts there */
    int ntoks = 0, i, p, pasting;
    size_t capacity = 0;

    /* With nothing to substitute or paste, place each token at the use as it is read. */
    if (a == NULL && !m->has_paste && m->nbody > 0) {
        push_expansion(pp, m, NULL, m->nbody)->name = name;
        return;
    }
    if (a != NULL && a->n > 0) {
        expanded = grow(NULL, a->n * sizeof(*expanded));
        nexpanded = grow(NULL, a->n * sizeof(*nexpanded));
        for (p = 0; p < a->n; p++) {
            expanded[p] = NULL;
            nexpanded[p] = -1;
        }
    }
    for (i = 0; i < m->nbody; i++) {
        pasting = m->body[i].kind == TOK_HASHHASH;
        if (pasting) {
            i++;    /* to its right side: there is one, see check_body */
        } else {
            start = ntoks;
            space = m->body[i].space;
        }
        p = a != NULL ? param_index(m, m->body[i]) : -1;
        part = &m->body[i];
        npart = 1;
        if (a != NULL && m->body[i].kind == TOK_HASH) {
            p = param_index(m, m->body[++i]);   /* there is one: see check_body */
            one = stringify(m->body[i - 1], a->toks[p], a->ntoks[p]);
            part = &one;
        } else if (p >= 0 && (pasting || (i + 1 < m->nbody && m->body[i + 1].kind == TOK_HASHHASH))) {
            part = a->toks[p];
            npart = a->ntoks[p];
        } else if (p >= 0) {
            if (nexpanded[p] < 0)
                expand_argument(pp, a->toks[p], a->ntoks[p], &expanded[p], &nexpanded[p]);
            part = expanded[p];
            npart = nexpanded[p];
        }
        if (pasting && is_gnu_comma(pp, m, i, p)) {
            if (a->left_out || (m->nparams == 1 && a->ntoks[p] == 0))
                ntoks--;    /* the comma */
            pasting = 0;
            space = m->body[i].space;
        }
        /* Pasting takes only the first token. Copy the rest of the argument in one go. */
        if (pasting && ntoks > start && npart > 0) {
            toks[ntoks - 1] = paste(pp, name, toks[ntoks - 1], *part++);
            npart--;
        }
        if (npart <= 0)
            continue;
        if ((size_t)ntoks + npart > capacity) {
            capacity = 2 * capacity;
            if (capacity < (size_t)ntoks + npart)
                capacity = (size_t)ntoks + npart;
            toks = grow(toks, capacity * sizeof(*toks));
        }
        if (npart == 1)
            toks[ntoks] = *part;
        else
            memcpy(toks + ntoks, part, npart * sizeof(*part));
        if (!pasting || ntoks == start) {
            toks[ntoks].bol = 0;
            toks[ntoks].space = space;
        }
        ntoks += npart;
    }
    for (p = 0; a != NULL && p < a->n; p++)
        free(expanded[p]);      /* NULL for one never expanded */
    free(expanded);
    free(nexpanded);
    if (ntoks == 0) {
        pp->pending_bol |= name.bol;
        pp->pending_space |= name.space;
        return;
    }
    for (i = 0; i < ntoks; i++) {
        toks[i].file = name.file;
        toks[i].line = name.line;
        toks[i].col = name.col;
    }
    toks[0].bol = name.bol;
    toks[0].space = name.space;
    push_expansion(pp, m, toks, ntoks);
}

/*
 * The token that the predefined macro t stands for (C99 6.10.8), with the
 * flags of t: for __LINE__ the number of the line t is on, and for __FILE__ a
 * string literal that spells the name of its file, with a '\' before each
 * '"' and '\' in it. A token from a macro's body is where the macro was
 * used, so that is the line and file it gives. GNU C's __COUNTER__ is 0 where
 * it is first expanded, and one more at each expansion after, as GCC has it:
 * the kernel's __UNIQUE_ID makes names with it. Its __BASE_FILE__ spells the
 * name of the file chk was given, in a file it includes too.
 */
static struct token builtin_value(struct pp *pp, struct token t)
{
    char *buf = NULL;
    size_t len = 0;
    const char *c;

    t.name = 0;
    if (is_word(t, "__LINE__") || is_word(t, "__COUNTER__")) {
        buf = grow(NULL, 3 * sizeof(int) + 1);      /* more digits than an int has */
        sprintf(buf, "%d", is_word(t, "__LINE__") ? t.line : pp->counter++);
        t.kind = TOK_NUMBER;
        t.start = buf;
        t.len = (int)strlen(buf);
        return t;
    }
    append_char(&buf, &len, '"');
    for (c = is_word(t, "__BASE_FILE__") ? pp->base_file : t.file; *c != '\0'; c++) {
        if (*c == '"' || *c == '\\')
            append_char(&buf, &len, '\\');
        append_char(&buf, &len, *c);
    }
    append_char(&buf, &len, '"');
    t.kind = TOK_STRING;
    t.start = buf;
    t.len = (int)len;
    return t;
}

/*
 * The value of the attribute name, or of scope::name, for __has_attribute: its
 * entry in gnu_attributes, under either spelling, packed or __packed__, and
 * with the scope gnu or __gnu__ if there is one. Any other name, or scope, is
 * 0, as an attribute GCC doesn't know is.
 */
static long attribute_value(const struct token *scope, struct token name)
{
    size_t i;

    if (name.len > 4 && strncmp(name.start, "__", 2) == 0 && strncmp(name.start + name.len - 2, "__", 2) == 0) {
        name.start += 2;
        name.len -= 4;
    }
    if (scope != NULL && !is_word(*scope, "gnu") && !is_word(*scope, "__gnu__"))
        return 0;
    for (i = 0; i < ARRAY_SIZE(gnu_attributes); i++) {
        if (strncmp(gnu_attributes[i].name, name.start, name.len) == 0 && gnu_attributes[i].name[name.len] == '\0')
            return scope != NULL ? gnu_attributes[i].gnu : gnu_attributes[i].plain;
    }
    return 0;
}

/*
 * '__has_attribute' '(' identifier ')'
 * '__has_attribute' '(' identifier ':' ':' identifier ')'
 * '__has_builtin' '(' identifier ')'
 *
 * GCC's tests, in GNU C, at name: a number, which says if GCC 16 knows the
 * attribute (see gnu_attributes), or if chk knows the built-in, function or
 * keyword (see builtins.c); 0 if not. They work anywhere, as a function-like
 * macro does, and so in #if. The operand is macro-expanded first, as GCC's is,
 * and must then be a name; an attribute may have a scope, with C23's :: before
 * it, which chk reads as two colons, having no :: token. After an error, it is
 * 0.
 */
static struct token has_operator(struct pp *pp, struct token name)
{
    struct token t, *raw = NULL, *toks;
    int nraw = 0, ntoks, depth = 0;
    long value = 0;
    char *text;
    struct token zero = name;

    zero.kind = TOK_NUMBER;
    zero.name = 0;
    zero.start = "0";
    zero.len = 1;
    if (!take_lparen(pp)) {
        pp_error(pp, name, "expected '(' after '%.*s'", name.len, name.start);
        return zero;
    }
    for (;;) {
        unexpanded_token(pp, &t);
        if (t.kind == TOK_EOF) {
            pp_error(pp, name, "unterminated '%.*s'", name.len, name.start);
            if (pp->expanding == NULL)
                exit(1);        /* it took the rest of the file */
            return zero;
        }
        if (t.kind == TOK_RPAREN && depth == 0)
            break;
        depth += (t.kind == TOK_LPAREN) - (t.kind == TOK_RPAREN);
        append(&raw, &nraw, t);
    }
    expand_argument(pp, raw, nraw, &toks, &ntoks);
    if (is_word(name, "__has_builtin")) {
        if (ntoks != 1 || !is_identifier(toks[0]))
            pp_error(pp, name, "'__has_builtin' needs the name of a built-in, such as __builtin_expect");
        else
            value = is_gnu_builtin(toks[0].start, toks[0].len);
    } else if (ntoks == 1 && is_identifier(toks[0])) {
        value = attribute_value(NULL, toks[0]);
    } else if (ntoks == 4 && is_identifier(toks[0]) && toks[1].kind == TOK_COLON && toks[2].kind == TOK_COLON &&
        is_identifier(toks[3])) {
        value = attribute_value(&toks[0], toks[3]);
    } else {
        pp_error(pp, name, "'__has_attribute' needs the name of an attribute, such as packed or gnu::packed");
    }
    text = alloc(3 * sizeof(long) + 1);
    sprintf(text, "%ld", value);
    name.kind = TOK_NUMBER;
    name.name = 0;
    name.start = text;
    name.len = (int)strlen(text);
    free(raw);
    free(toks);
    return name;
}

/* Report that t, in a use of _Pragma, isn't what should be there. */
static void pragma_expected(struct pp *pp, struct token t, const char *what)
{
    if (t.kind == TOK_EOF)
        pp_error(pp, t, "expected %s in '_Pragma', found end of file", what);
    else
        pp_error(pp, t, "expected %s in '_Pragma', found '%.*s'", what, t.len, t.start);
}

/*
 * pragma-operator:
 *     '_Pragma' '(' string-literal ')'
 *
 * Do what #pragma would do with the text of the string (C99 6.10.9): an
 * operator, not a directive, so that a macro can make a pragma, as in
 * #define DO(x) _Pragma(#x). chk ignores every pragma, so this checks the
 * form and makes no token; the '_Pragma', whose token is op, has been read.
 * Its flags go to whichever token comes next, as for an empty expansion.
 *
 * In GNU C, the operand is macro-expanded first, as GCC does, so the
 * kernel's _Pragma(__diag_str(GCC diagnostic push)) makes its string there.
 */
static void pragma_operator(struct pp *pp, struct token op)
{
    struct token t;

    unexpanded_token(pp, &t);
    if (t.kind != TOK_LPAREN) {
        pragma_expected(pp, t, "'('");
        return;
    }
    if (pp->options->gnu)
        pp_next_token(pp, &t);
    else
        unexpanded_token(pp, &t);
    if (t.kind != TOK_STRING) {
        pragma_expected(pp, t, "a string literal");
        return;
    }
    if (pp->options->gnu)
        pp_next_token(pp, &t);
    else
        unexpanded_token(pp, &t);
    if (t.kind != TOK_RPAREN)
        pragma_expected(pp, t, "')'");
    pp->pending_bol |= op.bol;
    pp->pending_space |= op.space;
}

/*
 * The next token of the program. A name of a macro is replaced by the
 * macro's body, which is then read in its turn, so a macro inside it is
 * expanded too. A function-like macro's name is replaced only when a '('
 * follows it. A name not replaced because its macro is being expanded is
 * marked, and never replaced, even when an argument it is in is read again in
 * the body of another macro (C99 6.10.3.4): #define x 2 * x makes f(x) 2 * x
 * with #define f(a) a, not 2 * 2 * x. __LINE__ and __FILE__ are replaced by
 * their values, unless they are the names of macros in pp->macros, and a use
 * of _Pragma is carried out. A call with the wrong arguments is read as the
 * macro's name alone, which the parser takes where it takes any name.
 */
void pp_next_token(struct pp *pp, struct token *t)
{
    struct macro *m;
    struct args a;

    for (;;) {
        unexpanded_token(pp, t);
        t->bol |= pp->pending_bol;
        t->space |= pp->pending_space;
        pp->pending_bol = 0;
        pp->pending_space = 0;
        if (t->kind == TOK_EOF || t->noexpand || !is_identifier(*t))
            return;
        if (is_word(*t, "_Pragma")) {
            pragma_operator(pp, *t);
            continue;
        }
        m = find_macro(pp, *t);
        if (m == NULL) {
            if (is_has_operator(pp, *t))
                *t = has_operator(pp, *t);
            else if (is_builtin(pp, *t))
                *t = builtin_value(pp, *t);
            return;
        }
        if (is_expanding(pp, m)) {
            t->noexpand = 1;
            return;
        }
        if (!m->is_function) {
            expand(pp, m, *t, NULL);
            continue;
        }
        if (!take_lparen(pp))
            return;
        if (!collect_args(pp, m, *t, &a)) {
            free_args(&a);
            t->noexpand = 1;
            return;
        }
        expand(pp, m, *t, &a);
        free_args(&a);
    }
}
