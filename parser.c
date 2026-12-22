#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "alloc.h"
#include "ast.h"
#include "builtins.h"
#include "chk.h"
#include "error.h"
#include "names.h"
#include "pp.h"
#include "parser.h"
#include "target.h"

/*
 * A declared name. The parser needs these to tell a typedef name from any
 * other name, and records the others too because they can hide a typedef
 * name: in a block with int T; the T is no longer a type. Each knows the node
 * that declared it, which a name used in an expression is linked to, and the
 * depth of its scope, so that a second declaration in the same scope can be
 * linked to the first.
 *
 * A tag is a symbol too, in a name space of its own: is_tag keeps struct T
 * and a typedef name T apart. Tags have the same scopes as the other names,
 * so they are kept here with them. See ROADMAP.md, "Tag design".
 *
 * Every identifier the parser reads is looked up, so each name has a list of
 * its own symbols, found by the name's number: see names.c. Each symbol is
 * also in one list of them all, newest first, which keeps the order they were
 * declared in: a scope ends by taking the newest ones off again, back to where
 * the scope began. A name's list has its newest symbol first too, so a lookup
 * finds the innermost declaration of a name, and a symbol being taken off is
 * always the first of its list.
 */

struct symbol {
    struct token name;
    int is_typedef;
    int is_tag;             /* 1 for the tag of a struct, union or enum */
    struct type *type;      /* the type the typedef name stands for */
    struct node *decl;      /* the node that declared it, or NULL for a built-in typedef name */
    int depth;              /* the depth of its scope: see struct parser */
    struct symbol *next;    /* the symbol declared before it */
    struct symbol *shadowed;    /* the next symbol of the same name, older */
};

struct parser {
    struct pp pp;       /* where the tokens come from */
    struct token tok;   /* current (lookahead) token */
    struct token prev;  /* the token consumed last */
    struct token ahead; /* the token after tok, when peek() has read it */
    int has_ahead;
    struct symbol *symbols;     /* every symbol in scope, newest first */
    int depth;                  /* the scopes open around the current token: 0 at file scope */
    struct symbol **named;      /* the same symbols, in a list for each name, by the name's number */
    int nnamed;                 /* the numbers named has room for */
    int failed;                 /* 1 from an error until recover: tok is then an end of file, which
                                   matches nothing, so that every parse function returns */
    struct token stopped;       /* the token the error stopped at, while failed */
    int ntaken;                 /* how many tokens have been consumed */
    int parens;                 /* the '(' and '[' consumed, less the ')' and ']' */
    int braces;                 /* the '{' consumed, less the '}' */
    int item;                   /* ntaken where the innermost item began: see begin_item */
    int resumed;                /* ntaken where recover stopped short of a new item, or -1 */
    struct node *leading_attrs; /* GNU C: attributes that started a block item, for the declaration
                                   they turned out to start: see parse_block_item */
};

static const char *token_file(struct parser *p, struct token t)
{
    return t.file != NULL ? t.file : p->pp.sc.filename;
}

/* Print an error at the token t. The parser goes on as if there were none: see error for one that stops it. */
static void report(struct parser *p, struct token t, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    report_error(token_file(p, t), t.line, t.col, fmt, ap);
    va_end(ap);
}

/*
 * The preprocessor's next token, as the parser takes it: a pp-number becomes
 * the constant it is, or is reported (C99 5.1.1.2, phase 7). A character that is
 * no token of C, such as @, is reported and left out. In GNU C, a name may be one of
 * GCC's other spellings of a keyword, such as __inline__.
 */
static void next_from_pp(struct parser *p, struct token *t)
{
    pp_next_token(&p->pp, t);
    while (t->kind == TOK_OTHER) {
        report(p, *t, "unexpected character '%.*s'", t->len, t->start);
        pp_next_token(&p->pp, t);
    }
    if (t->kind == TOK_PPNUMBER)
        t->kind = number_kind(t, p->pp.options->gnu);
    if (t->kind == TOK_IDENT && p->pp.options->gnu)
        t->kind = gnu_keyword(t);
}

/* Count the current token, a bracket, among those open. */
static void count_bracket(struct parser *p)
{
    switch (p->tok.kind) {
    case TOK_LPAREN:
    case TOK_LBRACKET:
        p->parens++;
        break;
    case TOK_RPAREN:
    case TOK_RBRACKET:
        p->parens--;
        break;
    case TOK_LBRACE:
        p->braces++;
        break;
    default:    /* '}' */
        p->braces--;
        break;
    }
}

/* Consume the current token. After an error there is none: tok stays the end that error made it. */
static void advance(struct parser *p)
{
    if (p->failed)
        return;
    if (p->tok.kind >= TOK_LPAREN && p->tok.kind <= TOK_RBRACKET)   /* the six brackets */
        count_bracket(p);
    p->ntaken++;
    p->prev = p->tok;
    if (p->has_ahead) {
        p->tok = p->ahead;
        p->has_ahead = 0;
    } else {
        next_from_pp(p, &p->tok);
    }
}

/*
 * The token after the current one, without consuming anything: it is read
 * and kept, and advance() takes it from there. Only a label needs this second
 * token of lookahead: see parse_statement.
 */
static struct token peek(struct parser *p)
{
    if (!p->has_ahead) {
        next_from_pp(p, &p->ahead);
        p->has_ahead = 1;
    }
    return p->ahead;
}

/*
 * Does an error at t only follow from another? Then it isn't printed. So it is
 * at a token right where recover stopped, which can't start an item; on the
 * line of the error printed last, as where a macro was called wrongly; and at a
 * token whose item goes on from that line, as where a string with no closing
 * quote took the ';'.
 */
static int is_follow_on(struct parser *p, struct token t)
{
    return p->ntaken == p->resumed || is_error_line(token_file(p, t), t.line) ||
        (p->ntaken != p->item && is_error_line(token_file(p, p->prev), p->prev.line));
}

/*
 * Report an error at t, and make the current token an end of file. It matches
 * nothing that a parse function looks for, and no loop goes on at it, so each
 * of them returns, back to the one that reads a list of statements,
 * declarations or members, which calls recover. Until then no other error is
 * reported.
 */
static void verror_at(struct parser *p, struct token t, const char *fmt, va_list ap)
{
    if (p->failed)
        return;
    if (!is_follow_on(p, t))
        report_error(token_file(p, t), t.line, t.col, fmt, ap);
    p->failed = 1;
    p->stopped = p->tok;
    p->tok.kind = TOK_EOF;
    p->tok.name = 0;
    p->tok.start = "";
    p->tok.len = 0;
}

/* Report an error at the current token. It returns, with an end of file as the current token: see verror_at. */
static void error(struct parser *p, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    verror_at(p, p->tok, fmt, ap);
    va_end(ap);
}

/* Report an error at the token t, as error does. */
static void error_at(struct parser *p, struct token t, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    verror_at(p, t, fmt, ap);
    va_end(ap);
}

/* If the current token is of the given kind, consume it and return 1. */
static int accept(struct parser *p, enum token_kind kind)
{
    if (p->tok.kind != kind)
        return 0;
    advance(p);
    return 1;
}

/* Report that something else was expected at the current token. */
static void expected(struct parser *p, const char *what)
{
    if (p->tok.kind == TOK_EOF)
        error(p, "expected %s, found end of file", what);
    else
        error(p, "expected %s, found '%.*s'", what, p->tok.len, p->tok.start);
}

/* The current token must be of the given kind: consume it or fail. */
static void expect(struct parser *p, enum token_kind kind)
{
    if (!accept(p, kind))
        expected(p, token_name(kind));
}

/* The innermost declaration of the name t in scope, as a tag or not, or NULL if there is none. */
static struct symbol *lookup_in(struct parser *p, struct token t, int is_tag)
{
    struct symbol *sym;

    if (t.name >= p->nnamed)
        return NULL;
    for (sym = p->named[t.name]; sym != NULL; sym = sym->shadowed) {
        if (sym->is_tag == is_tag)
            return sym;
    }
    return NULL;
}

/* The innermost declaration of the ordinary name t in scope, or NULL if there is none. */
static struct symbol *lookup(struct parser *p, struct token t)
{
    return lookup_in(p, t, 0);
}

/* Put sym in scope, as the newest symbol, at the current depth. */
static void push_symbol(struct parser *p, struct symbol *sym)
{
    int i, room;

    if (sym->name.name >= p->nnamed) {
        room = 2 * sym->name.name + 1;
        p->named = grow(p->named, room * sizeof(*p->named));
        for (i = p->nnamed; i < room; i++)
            p->named[i] = NULL;
        p->nnamed = room;
    }
    sym->depth = p->depth;
    sym->shadowed = p->named[sym->name.name];
    p->named[sym->name.name] = sym;
    sym->next = p->symbols;
    p->symbols = sym;
}

/*
 * Has the declaration of sym linkage, so that a block's extern int x; can mean
 * it? A function has, and a variable at file scope or declared extern (C99
 * 6.2.2). A built-in typedef name has no node.
 */
static int has_linkage(const struct symbol *sym)
{
    if (sym->decl == NULL)
        return 0;
    if (sym->decl->kind == NODE_FUNC)
        return 1;
    return sym->decl->kind == NODE_VAR && (sym->depth == 0 || sym->decl->storage.kind == TOK_EXTERN);
}

/*
 * Record a name, in the current scope: a typedef name for type, or another
 * name. decl is the node that declares it. If the innermost declaration of the
 * name so far is in the same scope, decl is linked to it, as redeclares:
 * whether a name may be declared twice is for the semantic phase. If it is
 * further out and has linkage, decl is linked to it as outer, for a block's
 * extern int x; to mean it. decl's own storage class isn't read yet here, so
 * the semantic phase decides whether decl has linkage to use the link.
 */
static void add_symbol(struct parser *p, struct token name, int is_typedef, struct type *type, struct node *decl)
{
    struct symbol *sym;

    sym = lookup(p, name);
    if (sym != NULL && sym->depth == p->depth && decl != NULL)
        decl->redeclares = sym->decl;
    else if (sym != NULL && decl != NULL && (decl->kind == NODE_VAR || decl->kind == NODE_FUNC) && has_linkage(sym))
        decl->outer = sym->decl;
    sym = alloc(sizeof(*sym));
    sym->name = name;
    sym->is_typedef = is_typedef;
    sym->type = type;
    sym->decl = decl;
    push_symbol(p, sym);
}

/*
 * Declare the tag of node n, a struct, union or enum node, in the current
 * scope, and link n's type to it. If the tag is declared in this scope
 * already, n declares it again: n is linked to the first node, which stays
 * the one every use of the tag links to.
 */
static void declare_tag(struct parser *p, struct node *n, struct type *type)
{
    struct symbol *sym;

    sym = lookup_in(p, n->tok, 1);
    if (sym != NULL && sym->depth == p->depth) {
        n->decl = sym->decl;
        type->decl = sym->decl;
        return;
    }
    sym = alloc(sizeof(*sym));
    sym->name = n->tok;
    sym->is_tag = 1;
    sym->decl = n;
    push_symbol(p, sym);
    type->decl = n;
}

/* Open a scope. Returns the newest symbol before it, for end_scope. */
static struct symbol *begin_scope(struct parser *p)
{
    p->depth++;
    return p->symbols;
}

/*
 * End the scope begun when outer was the newest symbol: forget the names
 * declared since then.
 */
static void end_scope(struct parser *p, struct symbol *outer)
{
    struct symbol *sym;

    while (p->symbols != outer) {
        sym = p->symbols;
        p->named[sym->name.name] = sym->shadowed;
        p->symbols = sym->next;
    }
    p->depth--;
}

/* Record the name a node declares, in the current scope. */
static void declare(struct parser *p, struct node *n)
{
    add_symbol(p, n->tok, n->kind == NODE_TYPEDEF, n->type, n);
}

/* A name that is there before any file, as a token of no file. */
static struct token builtin_name(const char *start)
{
    struct token name;

    memset(&name, 0, sizeof(name));
    name.kind = TOK_IDENT;
    name.start = start;
    name.len = (int)strlen(start);
    name.name = name_number(name.start, name.len);
    name.file = "<built-in>";
    return name;
}

/* The type of the letter c in a built-in's prototype, as builtins.c has the letters. */
static struct type *builtin_type(struct parser *p, char c)
{
    const struct target *target = p->pp.options->target;

    switch (c) {
    case 'v':
        return type_basic(TY_VOID);
    case 'b':
        return type_basic(TY_BOOL);
    case 'i':
        return type_basic(TY_INT);
    case 'u':
        return type_basic(TY_UINT);
    case 'l':
        return type_basic(TY_LONG);
    case 'L':
        return type_basic(TY_ULONG);
    case 'q':
        return type_basic(TY_LLONG);
    case 'Q':
        return type_basic(TY_ULLONG);
    case 'h':
        return type_basic(TY_USHORT);
    case 'U':
        return type_basic(basic_size(target, TY_LONG) == 8 ? TY_ULONG : TY_ULLONG);
    case 'z':
        return type_basic(target->size_type);
    case 'p':
        return pointer_to(type_basic(TY_VOID));
    case 'P':
        return pointer_to(qualified(type_basic(TY_VOID), Q_CONST));
    case 's':
        return pointer_to(qualified(type_basic(TY_CHAR), Q_CONST));
    case 'f':
        return type_basic(TY_FLOAT);
    case 'd':
        return type_basic(TY_DOUBLE);
    case 'D':
        return type_basic(TY_LDOUBLE);
    default:    /* 'R' */
        return pointer_to(type_basic(TY_ULLONG));
    }
}

/*
 * Declare the GCC built-in b as the function its prototype says: a func node
 * of its return type, whose parameters have no names, as in a declaration;
 * "v:" is (void), as one parameter of type void, and with '?' there is no
 * parameter list, as in a declaration with ().
 */
static void predeclare_builtin(struct parser *p, const struct builtin *b)
{
    struct node *func, **tail;
    const char *c;

    func = new_leaf(NODE_FUNC, builtin_name(b->name));
    func->type = builtin_type(p, b->proto[0]);
    tail = &func->lhs;
    if (b->proto[1] == ':' && b->proto[2] == '\0') {
        *tail = new_leaf(NODE_PARAM, func->tok);
        (*tail)->tok.len = 0;
        (*tail)->type = type_basic(TY_VOID);
    }
    for (c = b->proto + 2; *c != '\0'; c++) {     /* nothing after a '?' */
        if (*c == '.') {
            *tail = new_node(NODE_ELLIPSIS);
        } else {
            *tail = new_leaf(NODE_PARAM, func->tok);
            (*tail)->tok.len = 0;   /* no name, but where it is, as for an unnamed parameter */
            (*tail)->type = builtin_type(p, *c);
        }
        tail = &(*tail)->next;
    }
    declare(p, func);
}

/*
 * Declare the names that are there before any file, at file scope, which
 * GCC's <stdarg.h>, included by <stdio.h>, uses and no header declares:
 *
 * - the typedef name __builtin_va_list, which it makes va_list of. What it
 *   holds is up to the compiler, so to chk it is a type of its own kind, and
 *   nothing more.
 * - the functions __builtin_va_start, __builtin_va_end and __builtin_va_copy,
 *   which it makes va_start, va_end and va_copy into. Each is a func node with
 *   no parameter list: va_start takes the name of a parameter, which no
 *   declared function can, so the arguments are the semantic phase's to check.
 *
 * In GNU C, where the target has __int128, so are the typedef names
 * __int128_t and __uint128_t, as GCC has them: the kernel's u128 is one. So
 * are the GCC built-ins that are functions, with their prototypes, as
 * builtins.c gives them: see predeclare_builtin.
 */
static void predeclare(struct parser *p)
{
    static const char *const functions[] = { "__builtin_va_start", "__builtin_va_end", "__builtin_va_copy" };
    struct node *func;
    const struct builtin *b;
    size_t i;

    add_symbol(p, builtin_name("__builtin_va_list"), 1, type_basic(TY_VA_LIST), NULL);
    for (i = 0; i < ARRAY_SIZE(functions); i++) {
        func = new_leaf(NODE_FUNC, builtin_name(functions[i]));
        func->type = type_basic(TY_VOID);
        declare(p, func);
    }
    if (p->pp.options->gnu && has_int128(p->pp.options->target)) {
        add_symbol(p, builtin_name("__int128_t"), 1, type_basic(TY_INT128), NULL);
        add_symbol(p, builtin_name("__uint128_t"), 1, type_basic(TY_UINT128), NULL);
    }
    for (i = 0; p->pp.options->gnu && (b = gnu_builtin(i)) != NULL; i++) {
        if (b->proto != NULL)
            predeclare_builtin(p, b);
    }
}

/*
 * The type the current token names if it is a typedef name, or NULL. Only the
 * innermost declaration of the name counts: it may hide a typedef.
 */
static struct type *typedef_type(struct parser *p)
{
    struct symbol *sym;

    if (p->tok.kind != TOK_IDENT)
        return NULL;
    sym = lookup(p, p->tok);
    if (sym == NULL || !sym->is_typedef)
        return NULL;
    if (sym->decl != NULL && sym->decl->attrs != NULL)
        return named_type(sym->type, sym->decl);    /* GNU C: its attributes apply to the type */
    return sym->type;
}

/*
 * Type specifiers are counted in a sum. Each one has its own 2-bit field, so a
 * repeated one (long long) gives a different sum than a single one, and each
 * valid set of specifiers, in any order, has exactly one sum.
 */
enum {
    SPEC_VOID = 1 << 0,
    SPEC_CHAR = 1 << 2,
    SPEC_SHORT = 1 << 4,
    SPEC_INT = 1 << 6,
    SPEC_LONG = 1 << 8,
    SPEC_SIGNED = 1 << 10,
    SPEC_UNSIGNED = 1 << 12,
    SPEC_FLOAT = 1 << 14,
    SPEC_DOUBLE = 1 << 16,
    SPEC_BOOL = 1 << 18,
    SPEC_COMPLEX = 1 << 20,
    SPEC_INT128 = 1 << 22       /* GNU C's __int128 */
};

/* The weight of a type specifier token, or 0 if the token is not one. */
static int specifier_weight(enum token_kind kind)
{
    switch (kind) {
    case TOK_VOID:
        return SPEC_VOID;
    case TOK_CHAR:
        return SPEC_CHAR;
    case TOK_SHORT:
        return SPEC_SHORT;
    case TOK_INT:
        return SPEC_INT;
    case TOK_LONG:
        return SPEC_LONG;
    case TOK_SIGNED:
        return SPEC_SIGNED;
    case TOK_UNSIGNED:
        return SPEC_UNSIGNED;
    case TOK_FLOAT:
        return SPEC_FLOAT;
    case TOK_DOUBLE:
        return SPEC_DOUBLE;
    case TOK_BOOL:
        return SPEC_BOOL;
    case TOK_COMPLEX:
        return SPEC_COMPLEX;
    case TOK_INT128:
        return SPEC_INT128;
    default:
        return 0;
    }
}

static int is_type_specifier(struct parser *p)
{
    return specifier_weight(p->tok.kind) != 0;
}

/* The qualifier flag of a type qualifier token, or 0 if the token is not one. */
static int qualifier_flag(enum token_kind kind)
{
    switch (kind) {
    case TOK_CONST:
        return Q_CONST;
    case TOK_VOLATILE:
        return Q_VOLATILE;
    case TOK_RESTRICT:
        return Q_RESTRICT;
    case TOK_SEG_GS:            /* GNU C: x86's named address spaces, which qualify a type as const does */
        return Q_SEG_GS;
    case TOK_SEG_FS:
        return Q_SEG_FS;
    default:
        return 0;
    }
}

/*
 * Consume the current token, a type qualifier, and add it to quals. A repeated
 * qualifier is the same as one (C99): const const int is const int.
 */
static int add_qualifier(struct parser *p, int quals)
{
    int q;

    q = qualifier_flag(p->tok.kind);
    advance(p);
    return quals | q;
}

/* Does the current token start a struct, union or enum specifier? */
static int is_tag_start(struct parser *p)
{
    return p->tok.kind == TOK_STRUCT || p->tok.kind == TOK_UNION || p->tok.kind == TOK_ENUM;
}

/* Does the current token start a type: a type specifier, a qualifier, a struct or a typedef name? */
static int is_type_start(struct parser *p)
{
    return is_type_specifier(p) || p->tok.kind == TOK_FLOATN || qualifier_flag(p->tok.kind) != 0 || is_tag_start(p) ||
        typedef_type(p) != NULL || p->tok.kind == TOK_ATTRIBUTE || p->tok.kind == TOK_TYPEOF ||
        p->tok.kind == TOK_TYPEOF_UNQUAL || p->tok.kind == TOK_AUTO_TYPE;
}

/* Is t, a declaration's base type, GNU C's __auto_type, with any qualifiers? */
static int is_auto_type(const struct type *t)
{
    return t->kind == TY_TYPEOF && t->auto_type;
}

/* __auto_type declares only an object with an initializer: report it in a type that declares none. */
static void reject_auto_type(struct parser *p, const struct type *base, struct token where)
{
    if (is_auto_type(base))
        error_at(p, where, "'__auto_type' needs an object declared with an initializer");
}

/* Is kind a storage-class specifier? typedef is one too, in C's grammar. */
static int is_storage_class(enum token_kind kind)
{
    return kind == TOK_AUTO || kind == TOK_EXTERN || kind == TOK_REGISTER || kind == TOK_STATIC ||
        kind == TOK_TYPEDEF;
}

/*
 * Is kind a storage class or a function specifier: a declaration specifier
 * that isn't part of the type? inline is C99's one function specifier.
 */
static int is_storage_or_inline(enum token_kind kind)
{
    return is_storage_class(kind) || kind == TOK_INLINE;
}

/* Is storage, the storage class read with a declaration's specifiers, typedef? */
static int is_typedef(struct token storage)
{
    return storage.len > 0 && storage.kind == TOK_TYPEDEF;
}

/* Does the current token start a parameter declaration: a type, or a storage class, register int n? */
static int is_parameter_start(struct parser *p)
{
    return is_storage_or_inline(p->tok.kind) || is_type_start(p);
}

/*
 * extension:
 *     '__extension__'*
 *
 * GCC's __extension__ asks it not to warn about the extension that follows,
 * such as long long in C89: before a declaration, a member or an operand. chk
 * warns about nothing, so it reads them and makes no node.
 */
static void skip_extension(struct parser *p)
{
    while (p->tok.kind == TOK_EXTENSION)
        advance(p);
}

/*
 * Does the current token start a declaration rather than a statement? A
 * typedef name followed by a ':' is a label, T: ;, since labels have a name
 * space of their own. A declaration never has a ':' right after its type.
 */
static int is_declaration_start(struct parser *p)
{
    if (typedef_type(p) != NULL && peek(p).kind == TOK_COLON)
        return 0;
    return p->tok.kind == TOK_STATIC_ASSERT || is_storage_or_inline(p->tok.kind) || is_type_start(p);
}

/*
 * The type that t, a _FloatN keyword, names: in GNU C, _Float32, _Float64 and
 * _Float128 are IEEE's formats of 32, 64 and 128 bits, and _Float32x and
 * _Float64x wider ones, as GCC has them, each a type of its own: see
 * arithmetic_type in sema.c. chk takes no _Complex with them yet.
 */
static enum type_kind floatn_kind(struct token t)
{
    static const struct {
        const char *name;
        enum type_kind kind;
    } kinds[] = {
        { "_Float32", TY_FLOAT32 }, { "_Float64", TY_FLOAT64 }, { "_Float128", TY_FLOAT128 },
        { "_Float32x", TY_FLOAT32X }, { "_Float64x", TY_FLOAT64X }
    };
    size_t i;

    for (i = 0; i < ARRAY_SIZE(kinds); i++) {
        if (strncmp(kinds[i].name, t.start, t.len) == 0 && kinds[i].name[t.len] == '\0')
            return kinds[i].kind;
    }
    return TY_FLOAT128;     /* not reached: the scanner knows only those */
}

/* Where a list of items is, each of which the parser can recover after: see recover. */
enum item_place {
    IN_FILE,        /* external declarations */
    IN_BLOCK,       /* block items */
    IN_MEMBERS      /* the members of a struct or union */
};

/* What recover needs to know of the place an item starts. */
struct item_start {
    enum token_kind first;      /* the kind of its first token */
    int ntaken;                 /* as in struct parser */
    int parens;
    int braces;
};

static struct item_start begin_item(struct parser *p)
{
    struct item_start start;

    start.first = p->tok.kind;
    start.ntaken = p->ntaken;
    start.parens = p->parens;
    start.braces = p->braces;
    p->item = p->ntaken;
    return start;
}

/* Does kind start a statement, and nothing else? */
static int is_statement_keyword(enum token_kind kind)
{
    switch (kind) {
    case TOK_BREAK:
    case TOK_CASE:
    case TOK_CONTINUE:
    case TOK_DO:
    case TOK_FOR:
    case TOK_GOTO:
    case TOK_IF:
    case TOK_RETURN:
    case TOK_SWITCH:
    case TOK_WHILE:
        return 1;
    default:
        return 0;
    }
}

/*
 * A typedef with an error, typedef unknown_t T;, most often ends with the name
 * it was to declare, the token just consumed. Declare it, as int, if it isn't a
 * type already: else each use of it would be an error.
 */
static void declare_failed_typedef(struct parser *p)
{
    struct symbol *sym;

    if (p->prev.kind != TOK_IDENT)
        return;
    sym = lookup(p, p->prev);
    if (sym == NULL || !sym->is_typedef)
        add_symbol(p, p->prev, 1, type_basic(TY_INT), NULL);
}

/*
 * After an error in the item that began at start, skip to where the next one
 * may begin, and go on from there. The tokens skipped are only looked at for
 * how they nest, from the parentheses and braces open at the error. The next
 * item begins
 * - after a ';', but not one in the parentheses of a for header: one is
 *   taken as the end of the item in open parentheses only if it ends its line,
 *   as where a ')' was forgotten;
 * - after a '}' that closes a '{' skipped on the way, as of the body of a
 *   function whose declarator has the error, and a ';' right after it;
 * - at the '{' of the body of an if or a loop, whose header has the error, so
 *   that the body is read;
 * - at the '}' that ends the list the item is in;
 * - at a token that starts a statement or, first on its line, a declaration,
 *   as where a ';' was forgotten.
 * At the end of the file the parser stays failed, so that everything returns.
 */
static void recover(struct parser *p, struct item_start start, enum item_place place)
{
    int parens = p->parens - start.parens, open = p->braces - start.braces;
    int skipped = 0;    /* the braces skipped and not closed yet */
    int has_body = start.first == TOK_IF || start.first == TOK_FOR || start.first == TOK_WHILE ||
        start.first == TOK_SWITCH || start.first == TOK_DO;

    p->tok = p->stopped;
    p->failed = 0;
    p->leading_attrs = NULL;
    for (;; advance(p)) {
        switch (p->tok.kind) {
        case TOK_EOF:
            p->failed = 1;
            return;
        case TOK_LPAREN:
        case TOK_LBRACKET:
            parens++;
            continue;
        case TOK_RPAREN:
        case TOK_RBRACKET:
            if (parens > 0)
                parens--;
            continue;
        case TOK_LBRACE:
            if (skipped == 0 && open == 0 && parens == 0 && has_body && place == IN_BLOCK) {
                p->resumed = p->ntaken;
                return;
            }
            skipped++;
            continue;
        case TOK_RBRACE:
            if (skipped == 0 && open == 0 && place != IN_FILE) {
                p->resumed = p->ntaken;
                return;
            }
            if (skipped > 0)
                skipped--;
            else if (open > 0) {
                open--;
                continue;
            }
            if (skipped > 0)
                continue;
            advance(p);
            accept(p, TOK_SEMI);
            p->resumed = p->ntaken;
            return;
        case TOK_SEMI:
            if (skipped > 0 || (parens > 0 && !peek(p).bol))
                continue;
            if (start.first == TOK_TYPEDEF)
                declare_failed_typedef(p);
            advance(p);
            p->resumed = -1;
            return;
        default:
            if (skipped > 0 || open > 0 || p->ntaken == start.ntaken)
                continue;
            if ((place == IN_BLOCK && is_statement_keyword(p->tok.kind) && (parens == 0 || p->tok.bol)) ||
                (parens == 0 && p->tok.bol && is_declaration_start(p))) {
                p->resumed = p->ntaken;
                return;
            }
        }
    }
}

/* The type a set of specifiers names, or NULL if C doesn't allow that set. */
static struct type *type_of_specifiers(int spec)
{
    switch (spec) {
    case SPEC_VOID:
        return type_basic(TY_VOID);
    case SPEC_BOOL:                     /* C99: alone, like void */
        return type_basic(TY_BOOL);
    case SPEC_CHAR:
        return type_basic(TY_CHAR);
    case SPEC_SIGNED + SPEC_CHAR:
        return type_basic(TY_SCHAR);
    case SPEC_UNSIGNED + SPEC_CHAR:
        return type_basic(TY_UCHAR);
    case SPEC_SHORT:
    case SPEC_SHORT + SPEC_INT:
    case SPEC_SIGNED + SPEC_SHORT:
    case SPEC_SIGNED + SPEC_SHORT + SPEC_INT:
        return type_basic(TY_SHORT);
    case SPEC_UNSIGNED + SPEC_SHORT:
    case SPEC_UNSIGNED + SPEC_SHORT + SPEC_INT:
        return type_basic(TY_USHORT);
    case SPEC_INT:
    case SPEC_SIGNED:
    case SPEC_SIGNED + SPEC_INT:
        return type_basic(TY_INT);
    case SPEC_UNSIGNED:
    case SPEC_UNSIGNED + SPEC_INT:
        return type_basic(TY_UINT);
    case SPEC_LONG:
    case SPEC_LONG + SPEC_INT:
    case SPEC_SIGNED + SPEC_LONG:
    case SPEC_SIGNED + SPEC_LONG + SPEC_INT:
        return type_basic(TY_LONG);
    case SPEC_UNSIGNED + SPEC_LONG:
    case SPEC_UNSIGNED + SPEC_LONG + SPEC_INT:
        return type_basic(TY_ULONG);
    case 2 * SPEC_LONG:                                 /* long long: C99 */
    case 2 * SPEC_LONG + SPEC_INT:
    case SPEC_SIGNED + 2 * SPEC_LONG:
    case SPEC_SIGNED + 2 * SPEC_LONG + SPEC_INT:
        return type_basic(TY_LLONG);
    case SPEC_UNSIGNED + 2 * SPEC_LONG:
    case SPEC_UNSIGNED + 2 * SPEC_LONG + SPEC_INT:
        return type_basic(TY_ULLONG);
    case SPEC_INT128:                                   /* GNU C: alone, or with signed or unsigned */
    case SPEC_SIGNED + SPEC_INT128:
        return type_basic(TY_INT128);
    case SPEC_UNSIGNED + SPEC_INT128:
        return type_basic(TY_UINT128);
    case SPEC_FLOAT:
        return type_basic(TY_FLOAT);
    case SPEC_DOUBLE:
        return type_basic(TY_DOUBLE);
    case SPEC_LONG + SPEC_DOUBLE:
        return type_basic(TY_LDOUBLE);
    case SPEC_FLOAT + SPEC_COMPLEX:                     /* C99 */
        return type_basic(TY_CFLOAT);
    case SPEC_DOUBLE + SPEC_COMPLEX:
        return type_basic(TY_CDOUBLE);
    case SPEC_LONG + SPEC_DOUBLE + SPEC_COMPLEX:
        return type_basic(TY_CLDOUBLE);
    default:
        return NULL;
    }
}

/*
 * Is spec a set that names no type yet, but can still become one? Only
 * _Complex makes such sets: _Complex and long _Complex wait for their float or
 * double, which may come later, as in _Complex double.
 */
static int is_incomplete_set(int spec)
{
    return spec == SPEC_COMPLEX || spec == SPEC_LONG + SPEC_COMPLEX;
}

static struct type *parse_tag_specifier(struct parser *p, struct node **def);
static struct type *parse_typeof_specifier(struct parser *p, struct node **def);
static struct node *parse_type_name(struct parser *p);
static struct node *parse_builtin_type_name(struct parser *p);
static struct node *parse_generic_selection(struct parser *p);
static struct node *parse_attributed_statement(struct parser *p, struct node *attrs);
static struct node *parse_block_item(struct parser *p);
static struct node *parse_statement(struct parser *p);
static struct node *parse_string(struct parser *p);
static struct node *parse_compound_statement(struct parser *p);

static struct node *parse_assignment_expression(struct parser *p);

/* Can the current token be an attribute's name: a name, or a keyword, as const is? */
static int is_attribute_word(struct parser *p)
{
    return p->tok.kind != TOK_STRING && p->tok.kind != TOK_CHARCONST &&
        (isalpha((unsigned char)p->tok.start[0]) || p->tok.start[0] == '_');
}

/*
 * attribute:
 *     word ('(' (assignment-expression (',' assignment-expression)*)? ')')?
 *
 * One of GNU C's attributes, as GCC reads it: a word, a name or a keyword
 * such as const, which may take arguments. Returns its attribute node, whose
 * lhs lists the arguments. What each attribute means, and which arguments it
 * takes, is for the semantic phase: the arguments are read as expressions, so
 * format(printf, 1, 2) has the name printf, and mode(DI) the name DI, which no
 * declaration needs to declare.
 */
static struct node *parse_attribute(struct parser *p)
{
    struct node *n, *arg, **arg_tail;

    if (!is_attribute_word(p))
        expected(p, "the name of an attribute");
    n = new_leaf(NODE_ATTRIBUTE, p->tok);
    advance(p);
    if (accept(p, TOK_LPAREN) && !accept(p, TOK_RPAREN)) {
        arg_tail = &n->lhs;
        do {
            arg = parse_assignment_expression(p);
            *arg_tail = arg;
            arg_tail = &arg->next;
        } while (accept(p, TOK_COMMA));
        expect(p, TOK_RPAREN);
    }
    return n;
}

/*
 * attributes:
 *     attribute-specifier+
 *
 * attribute-specifier:
 *     '__attribute__' '(' '(' attribute? (',' attribute?)* ')' ')'
 *
 * GNU C's attributes: an empty one is allowed and makes nothing. The current
 * token is the first __attribute__. Returns a list of attribute nodes, in
 * source order, or NULL if every one was empty.
 */
static struct node *parse_attributes(struct parser *p)
{
    struct node *first = NULL, **tail = &first;

    while (accept(p, TOK_ATTRIBUTE)) {
        expect(p, TOK_LPAREN);
        expect(p, TOK_LPAREN);
        do {
            if (p->tok.kind == TOK_COMMA || p->tok.kind == TOK_RPAREN)
                continue;   /* an empty attribute */
            *tail = parse_attribute(p);
            tail = &(*tail)->next;
        } while (accept(p, TOK_COMMA));
        expect(p, TOK_RPAREN);
        expect(p, TOK_RPAREN);
    }
    return first;
}

/*
 * Give each node of list that a declaration declares a copy of the attribute
 * nodes attrs, before those it has: the attributes of the specifiers apply to
 * every declarator, and come before a declarator's own (see
 * parse_declarator_attributes), as in the source.
 */
static void add_attributes(struct node *list, struct node *attrs)
{
    struct node *n, *a, *own, **tail;

    for (n = list; n != NULL; n = n->next) {
        if (n->kind == NODE_STRUCT || n->kind == NODE_UNION || n->kind == NODE_ENUM)
            continue;   /* a body written in the specifiers, before the declarators */
        own = n->attrs;
        tail = &n->attrs;
        for (a = attrs; a != NULL; a = a->next) {
            *tail = new_leaf(NODE_ATTRIBUTE, a->tok);
            (*tail)->lhs = a->lhs;
            tail = &(*tail)->next;
        }
        *tail = own;
    }
}

/*
 * asm-label:
 *     ('asm' '(' string ')')?
 *
 * GNU C: the name the assembler knows a declaration by, written after its
 * declarator and before its attributes, as in register unsigned long sp
 * asm ("rsp"). n is the node it declares.
 */
static void parse_asm_label(struct parser *p, struct node *n)
{
    if (!accept(p, TOK_ASM))
        return;
    expect(p, TOK_LPAREN);
    if (p->tok.kind != TOK_STRING)
        expected(p, "a string literal, the name 'asm' gives");
    n->asm_label = parse_string(p);
    expect(p, TOK_RPAREN);
}

/*
 * declarator-attributes:
 *     attributes?
 *
 * GNU C: the attributes after a declarator are its own, as in int x
 * __attribute__((aligned(8))) = 1, or a member's after its width. n is the
 * node it declares; they follow those it has, from before its declarator.
 */
static void parse_declarator_attributes(struct parser *p, struct node *n)
{
    struct node **tail;

    if (p->tok.kind != TOK_ATTRIBUTE)
        return;
    for (tail = &n->attrs; *tail != NULL; tail = &(*tail)->next)
        ;
    *tail = parse_attributes(p);
}

/*
 * declarator-start:
 *     attributes?
 *
 * GNU C: attributes before a declarator, after a ',', are its own, as in the
 * kernel's int a, __maybe_unused b. Before the first, the specifiers have
 * read them, and they are the declaration's. GCC takes none before a
 * member's declarator. n is the node it declares.
 */
static void parse_leading_declarator_attributes(struct parser *p, struct node *n)
{
    if (p->tok.kind == TOK_ATTRIBUTE)
        n->attrs = parse_attributes(p);
}

/*
 * type-specifiers:
 *     type-qualifier* typedef-name type-qualifier*
 *     type-qualifier* struct-specifier type-qualifier*
 *     (type-specifier | type-qualifier)+
 *
 * type-specifier: one of
 *     'void' 'char' 'short' 'int' 'long' 'float' 'double' 'signed' 'unsigned' '_Bool'
 *     '_Complex'
 *
 * type-qualifier: one of
 *     'const' 'volatile' 'restrict'
 *
 * Any order is fine, but only the sets C lists. Every part of a valid set is
 * valid too, but for the sets with _Complex (see is_incomplete_set), so the set
 * is checked after each specifier and the error points at the one that spoils
 * it. At least one type specifier is needed: chk has no implicit int.
 *
 * Qualifiers go with any set, so they are kept apart from the sum, and the
 * type is qualified once the specifiers end. A qualifier may repeat (C99).
 *
 * A struct, union or enum with a body makes a node: it goes to *def, which is
 * set to NULL first. def itself may be NULL, where a definition makes no node.
 *
 * storage-class-specifier: one of
 *     'typedef' 'extern' 'static' 'auto' 'register'
 *
 * A storage class may come in any position too, int static x, and goes to
 * *storage, which is emptied first. Only one is allowed (C89 6.5.1). Where the
 * caller passes NULL, in a type name or a struct member, none is allowed: a
 * storage class doesn't start a type, so sizeof (static int) is an error.
 *
 * function-specifier:
 *     'inline'
 *
 * inline (C99) is read where a storage class is, in any position, and sets
 * *is_inline. It may repeat. That only a function may be inline is semantic.
 *
 * A typedef name is a whole set by itself, so no specifier may come with it,
 * only qualifiers: const T and T const. It is only looked for while there is no
 * type yet: in unsigned T, the T is the declarator's name. A struct, union or
 * enum specifier is a whole set too, but it starts with a keyword, so unsigned
 * struct S is an error.
 */
static struct type *parse_type_specifiers(struct parser *p, struct node **def, struct token *storage,
    int *is_inline, struct node **attrs)
{
    int spec = 0;
    int quals = 0;
    struct type *type = NULL;
    struct node **attr_tail = attrs;

    *attrs = p->leading_attrs;  /* read already, by parse_block_item */
    p->leading_attrs = NULL;
    while (*attr_tail != NULL)
        attr_tail = &(*attr_tail)->next;
    if (def != NULL)
        *def = NULL;
    if (storage != NULL) {
        memset(storage, 0, sizeof(*storage));   /* no storage class: kind TOK_EOF, len 0 */
        *is_inline = 0;
    }
    for (;;) {
        if (p->tok.kind == TOK_ATTRIBUTE) {
            *attr_tail = parse_attributes(p);
            while (*attr_tail != NULL)
                attr_tail = &(*attr_tail)->next;
        } else if (qualifier_flag(p->tok.kind) != 0) {
            quals = add_qualifier(p, quals);
        } else if (storage != NULL && is_storage_class(p->tok.kind)) {
            if (storage->len > 0)
                error(p, "multiple storage classes in declaration specifiers");
            *storage = p->tok;
            advance(p);
        } else if (storage != NULL && p->tok.kind == TOK_INLINE) {
            *is_inline = 1;
            advance(p);
        } else if (type == NULL && spec == 0 && typedef_type(p) != NULL) {
            type = typedef_type(p);
            advance(p);
        } else if (p->tok.kind == TOK_TYPEOF || p->tok.kind == TOK_TYPEOF_UNQUAL) {
            if (type != NULL || spec != 0)
                error(p, "invalid combination of type specifiers");
            type = parse_typeof_specifier(p, def);
        } else if (p->tok.kind == TOK_AUTO_TYPE) {  /* GNU C: the type of its object's initializer */
            if (type != NULL || spec != 0)
                error(p, "invalid combination of type specifiers");
            advance(p);
            type = typeof_type(NULL, 0);    /* its expression is the initializer: see parse_auto_declarator */
            type->auto_type = 1;
        } else if (is_tag_start(p)) {
            if (type != NULL || spec != 0)
                error(p, "invalid combination of type specifiers");
            type = parse_tag_specifier(p, def);
        } else if (p->tok.kind == TOK_FLOATN) {     /* GNU C: a whole type alone, as a typedef name is */
            if (type != NULL || spec != 0)
                error(p, "invalid combination of type specifiers");
            type = type_basic(floatn_kind(p->tok));
            advance(p);
        } else if (is_type_specifier(p)) {
            if (type != NULL && spec == 0)     /* the type came from a typedef name or a tag */
                error(p, "invalid combination of type specifiers");
            if (p->tok.kind == TOK_INT128 && !has_int128(p->pp.options->target))
                error(p, "'__int128' isn't on this target, whose long is %d bytes",
                    basic_size(p->pp.options->target, TY_LONG));
            spec += specifier_weight(p->tok.kind);
            type = type_of_specifiers(spec);
            if (type == NULL && !is_incomplete_set(spec))
                error(p, "invalid combination of type specifiers");
            advance(p);
        } else {
            break;
        }
    }
    if (type == NULL && spec != 0)
        error(p, "'_Complex' needs 'float', 'double' or 'long double'");
    if (type == NULL) {
        expected(p, "type");
        type = type_basic(TY_INT);
    }
    return qualified(type, quals);
}

/*
 * pointer:
 *     '*' (type-qualifier | attributes)* pointer?
 *
 * Each '*' makes a pointer to the type so far, so in int **pp the type is a
 * pointer to a pointer to int. The stars belong to the declarator, not to the
 * type specifiers: they apply to one name only.
 *
 * The qualifiers after a '*' qualify that pointer: char *const p is a const
 * pointer to char, while in const char *p the char is const. GNU C's
 * attributes may come among them, as in void * __must_check f(void): they go
 * with that pointer, in order, and what each means is the semantic phase's.
 */
static struct type *parse_pointer(struct parser *p, struct type *type)
{
    struct node *attrs, **tail;
    int quals;

    while (accept(p, TOK_STAR)) {
        quals = 0;
        attrs = NULL;
        tail = &attrs;
        while (qualifier_flag(p->tok.kind) != 0 || p->tok.kind == TOK_ATTRIBUTE) {
            if (p->tok.kind != TOK_ATTRIBUTE) {
                quals = add_qualifier(p, quals);
                continue;
            }
            for (*tail = parse_attributes(p); *tail != NULL; tail = &(*tail)->next)
                ;
        }
        type = qualified(pointer_to(type), quals);  /* a new type, whose own attributes these are */
        type->attrs = attrs;
    }
    return type;
}

static struct node *parse_conditional_expression(struct parser *p);
static struct node *parse_parameter_list(struct parser *p);
static struct type *parse_function_suffix(struct parser *p, struct type *type);

/*
 * declarator-suffixes:
 *     ('[' array-size ']' | '(' parameter-list? ')')*
 *
 * array-size:
 *     type-qualifier* constant-expression?
 *     'static' type-qualifier* constant-expression
 *     type-qualifier+ 'static' constant-expression
 *     type-qualifier* '*'
 *
 * constant-expression:
 *     conditional-expression
 *
 * The qualifiers, static and [*] are C99, for a parameter of array type:
 * int a[static const 3] is a const pointer to at least 3 ints, and [*] is an
 * array of variable length, in a prototype that names no size. C99 allows them
 * only on a parameter's outermost array, which is for the semantic phase to
 * check. A '*' is [*] only when a ']' follows it: [*p] is a size.
 *
 * The first suffix is the outermost: int m[2][3] is an array of 2 arrays of 3
 * ints, and int *f(void) is a function returning a pointer. So each suffix
 * wraps the type the suffixes after it have built, which the recursion does
 * on its way back. Whether a size is really constant is for the semantic
 * phase to check.
 */
static struct type *parse_declarator_suffixes(struct parser *p, struct type *type)
{
    struct node *size = NULL;
    int quals = 0;
    int is_static, is_star = 0;
    struct type *array;

    if (accept(p, TOK_LBRACKET)) {
        is_static = accept(p, TOK_STATIC);
        while (qualifier_flag(p->tok.kind) != 0)
            quals = add_qualifier(p, quals);
        if (!is_static && quals != 0)
            is_static = accept(p, TOK_STATIC);
        if (is_static) {        /* static needs a size */
            size = parse_conditional_expression(p);
        } else if (p->tok.kind == TOK_STAR && peek(p).kind == TOK_RBRACKET) {
            advance(p);
            is_star = 1;
        } else if (p->tok.kind != TOK_RBRACKET) {
            size = parse_conditional_expression(p);
        }
        expect(p, TOK_RBRACKET);
        array = array_of(parse_declarator_suffixes(p, type), size);
        array->array_quals = quals;
        array->array_static = is_static;
        array->array_star = is_star;
        return array;
    }
    if (accept(p, TOK_LPAREN))
        return parse_function_suffix(p, type);
    return type;
}

/*
 * The rest of a function suffix, after its '(': parameter-list? ')', and then
 * the suffixes that follow it. It is split out for an abstract declarator,
 * which must consume a '(' before it knows whether a parameter list or a
 * nested declarator follows.
 *
 * A parameter list is a scope of its own: the names declared in it are
 * forgotten at its ')'. A function definition declares them again for its
 * body.
 */
static struct type *parse_function_suffix(struct parser *p, struct type *type)
{
    struct node *params = NULL;
    struct symbol *outer;   /* the symbols visible before the parameters */

    outer = begin_scope(p);
    if (p->tok.kind != TOK_RPAREN)
        params = parse_parameter_list(p);
    expect(p, TOK_RPAREN);
    end_scope(p, outer);
    return func_returning(parse_declarator_suffixes(p, type), params);
}

/* Must a declarator have a name, or may it have none? */
enum name_rule {
    NAME_REQUIRED,  /* a var or typedef: int *p */
    NAME_OPTIONAL,  /* a parameter: int *p or int * */
    NAME_NONE       /* an abstract declarator, in a type name: int * */
};

/*
 * declarator:
 *     pointer direct-declarator
 *
 * direct-declarator:
 *     identifier declarator-suffixes
 *     '(' attribute-specifier* declarator ')' declarator-suffixes
 *
 * abstract-declarator:
 *     pointer ('(' abstract-declarator ')')? declarator-suffixes
 *
 * Returns the type of the declared name, built on base, and stores the name
 * in *name. With NAME_NONE the declarator is abstract: it has no name, and
 * *name is left alone. With NAME_OPTIONAL it may be either. The stars apply
 * to base first and the suffixes after them, so int *a[3] is an array of 3
 * pointers.
 *
 * Parentheses turn that order around: in int (*p)[3], the [3] after the ')'
 * applies before the star inside, so p is a pointer to an array, and in
 * int (*fp)(void), fp is a pointer to a function. But the inside is read
 * before the suffixes are known. So it is read on top of a placeholder, and
 * once the suffixes have been read, the type they built takes the
 * placeholder's place in the inner chain.
 *
 * Without a name, a '(' may start either a nested declarator or a parameter
 * list. The token after it decides: a type or a ')' starts a parameter list,
 * so int (*) is a pointer, while int (int) and int () are functions. Where a
 * name is optional, a typedef name after the '(' is a type, as C89 says: in
 * f(int (T)), the parameter is a function taking a T, not an int named T.
 *
 * In GNU C, attributes may follow the '(', as in the kernel's
 * efi_status_t (__efiapi *f)(void): where a declarator follows them, they go
 * with the first pointer inside, the one they come before, as they would
 * after its '*'; where a parameter list does, with its first parameter.
 */
static struct type *parse_declarator_type(struct parser *p, struct type *base, struct token *name,
                                         enum name_rule rule)
{
    struct type placeholder;
    struct type *outer, *inner, *t;
    struct node *attrs = NULL, **tail;

    outer = parse_pointer(p, base);
    if (!accept(p, TOK_LPAREN)) {
        if (rule == NAME_REQUIRED || (rule == NAME_OPTIONAL && p->tok.kind == TOK_IDENT)) {
            *name = p->tok;
            expect(p, TOK_IDENT);
        }
        return parse_declarator_suffixes(p, outer);
    }
    if (p->tok.kind == TOK_ATTRIBUTE)   /* a keyword in GNU C only */
        attrs = parse_attributes(p);
    if (rule != NAME_REQUIRED && (is_parameter_start(p) || p->tok.kind == TOK_RPAREN)) {
        if (is_type_start(p))
            p->leading_attrs = attrs;   /* the first parameter's: see parse_type_specifiers */
        return parse_function_suffix(p, outer);
    }
    inner = parse_declarator_type(p, &placeholder, name, rule);
    expect(p, TOK_RPAREN);
    outer = parse_declarator_suffixes(p, outer);
    if (inner == &placeholder)      /* nothing inside but the name: int (x), which keeps no attributes */
        return outer;
    for (t = inner; t->base != &placeholder; t = t->base)
        ;
    t->base = outer;
    if (attrs != NULL && t->kind == TY_PTR) {   /* before the ones after its '*' */
        for (tail = &attrs; *tail != NULL; tail = &(*tail)->next)
            ;
        *tail = t->attrs;
        t->attrs = attrs;
    }
    return inner;
}

/* A struct, union or enum node for a tagged type, to match its kind. */
static struct node *new_tag_node(struct type *type)
{
    struct node *n;

    if (type->kind == TY_ENUM)
        n = new_node(NODE_ENUM);
    else if (type->kind == TY_UNION)
        n = new_node(NODE_UNION);
    else
        n = new_node(NODE_STRUCT);
    n->tok = type->tag;
    return n;
}

/*
 * The nodes of a declaration: the struct node of a body in its specifiers, if
 * there is one, then the declarators' nodes. struct S { int x; } a; dumps the
 * struct before the var that uses it.
 */
static struct node *with_definition(struct node *def, struct node *list)
{
    if (def == NULL)
        return list;
    def->next = list;
    return def;
}

/*
 * struct-declarator:
 *     declarator declarator-attributes
 *     declarator? ':' constant-expression declarator-attributes
 *
 * A field node. A bit-field's width goes in lhs; it is a constant-expression,
 * as in an array size, and is not evaluated. A bit-field with no name, int : 0;,
 * is padding: it has no declarator at all, so its type is the specifiers'.
 */
static struct node *parse_struct_declarator(struct parser *p, struct type *base)
{
    struct node *n;

    n = new_node(NODE_FIELD);
    if (p->tok.kind == TOK_COLON)
        n->type = base;
    else
        n->type = parse_declarator_type(p, base, &n->tok, NAME_REQUIRED);
    if (accept(p, TOK_COLON))
        n->lhs = parse_conditional_expression(p);
    parse_declarator_attributes(p, n);
    return n;
}

/*
 * struct-declaration:
 *     type-specifiers struct-declarator (',' struct-declarator)* ';'
 *     struct-or-union-specifier ';'
 *
 * Returns a list of field nodes, one per declarator. A member's name is not
 * declared in the name table: each struct has a name space of its own, so a
 * member never hides a typedef name. In struct { T T; T *p; }, both are fields.
 * A struct defined in the specifiers comes first, as in any declaration.
 *
 * A struct or union with a body but no tag may stand alone, with no
 * declarator: struct { union { int a; long b; }; }. It is an anonymous member,
 * whose members are those of the struct around it (C11 6.7.2.1; glibc's
 * <signal.h> has one). Its field node has no name. Any other member needs one,
 * but with -fms-extensions, as Microsoft's compiler and GCC have it, any struct
 * or union may be one, tagged or named by a typedef: struct S; and T; (the
 * kernel builds with it).
 */
static struct node *parse_struct_declaration(struct parser *p)
{
    struct node *first, *last, *def, *attrs;
    struct type *base;
    struct token start = p->tok;

    base = parse_type_specifiers(p, &def, NULL, NULL, &attrs);
    reject_auto_type(p, base, start);
    if (p->tok.kind == TOK_SEMI) {
        if (p->pp.options->ms && (base->kind == TY_STRUCT || base->kind == TY_UNION))
            ;
        else if (def == NULL || def->kind == NODE_ENUM || def->tok.len > 0)
            error(p, "a member needs a name, unless it is a struct or union with no tag");
        advance(p);
        first = new_node(NODE_FIELD);
        first->tok = start;     /* where it is, for errors; with no length, it has no name */
        first->tok.len = 0;
        first->type = base;
        add_attributes(first, attrs);
        return with_definition(def, first);
    }
    first = last = parse_struct_declarator(p, base);
    while (accept(p, TOK_COMMA))
        last = last->next = parse_struct_declarator(p, base);
    expect(p, TOK_SEMI);
    add_attributes(first, attrs);
    return with_definition(def, first);
}

static struct node *parse_static_assert(struct parser *p);

/*
 * The body of a struct or union, between its braces:
 *     (extension (struct-declaration | static-assert-declaration) | gnu-semicolon)+
 * Returns the list of fields, and of the structs defined and the assertions
 * among them. GNU C allows a body with none, struct S {}, whose size is 0:
 * the kernel has them, where a configuration leaves out every member.
 */
static struct node *parse_struct_body(struct parser *p)
{
    struct node *first;
    struct node **tail;     /* where the next field goes */
    struct item_start start;

    if (p->tok.kind == TOK_RBRACE && p->pp.options->gnu)
        return NULL;
    if (p->tok.kind == TOK_RBRACE) {
        error(p, "a struct or union with no members is GNU C");
        return NULL;
    }
    first = NULL;
    tail = &first;
    do {
        start = begin_item(p);
        if (p->pp.options->gnu && accept(p, TOK_SEMI))     /* struct S { int a;; } */
            continue;
        skip_extension(p);
        if (p->tok.kind == TOK_STATIC_ASSERT)
            *tail = parse_static_assert(p);
        else
            *tail = parse_struct_declaration(p);
        while (*tail != NULL)
            tail = &(*tail)->next;
        if (p->failed)
            recover(p, start, IN_MEMBERS);
    } while (p->tok.kind != TOK_RBRACE && p->tok.kind != TOK_EOF);   /* C89 wants at least one */
    return first;
}

/*
 * enumerator:
 *     identifier attributes? ('=' constant-expression)?
 *
 * The value is a constant-expression, as in a case label, kept as written.
 * GNU C's attributes are the enumerator's own, as GLib marks a deprecated one;
 * GCC takes them only here, before the '='.
 *
 * An enumerator is an ordinary name, like a variable, so it can hide a typedef
 * name: after enum { T };, T * x; is a multiplication. Its scope begins after
 * its value (C89 6.1.2.1), so it is declared last: in enum { T = sizeof (T) },
 * the T in the sizeof is still the type.
 */
static struct node *parse_enumerator(struct parser *p)
{
    struct node *n;

    n = new_node(NODE_ENUMERATOR);
    expect(p, TOK_IDENT);
    n->tok = p->prev;
    parse_declarator_attributes(p, n);
    if (accept(p, TOK_ASSIGN))
        n->lhs = parse_conditional_expression(p);
    declare(p, n);
    return n;
}

/*
 * The body of an enum, between its braces: enumerator (',' enumerator)* ','?.
 * A comma may follow the last enumerator (C99): enum { A, B, }. There must
 * still be one enumerator at least, so enum { } and enum { , } are errors.
 */
static struct node *parse_enum_body(struct parser *p)
{
    struct node *first, *last;

    first = last = parse_enumerator(p);
    while (accept(p, TOK_COMMA) && p->tok.kind != TOK_RBRACE)
        last = last->next = parse_enumerator(p);
    return first;
}

/*
 * struct-specifier:
 *     ('struct' | 'union') attribute-specifier* identifier? '{' struct-declaration+ '}' attribute-specifier*
 *     ('struct' | 'union') attribute-specifier* identifier
 * enum-specifier:
 *     'enum' attribute-specifier* identifier? '{' enumerator (',' enumerator)* ','? '}' attribute-specifier*
 *     'enum' attribute-specifier* identifier
 *
 * The three are read alike: only the body and the kind of type and node
 * differ. Without a tag, the tag's token has length 0, like an unnamed
 * parameter's, and a body must follow: nothing else could name the type again.
 * A body makes a struct, union or enum node, with the fields or enumerators as
 * lhs, which goes to *def; def is NULL where a definition makes no node, as in
 * a type name. So does struct S; alone, with no body.
 *
 * The type is linked to the node of its tag (C99 6.7.2.3):
 * - a body, and struct S; alone, declare S in the current scope. A body
 *   declares it before its members, which may point to S itself.
 * - any other struct S means the S in scope, however far out, or if there is
 *   none, declares S in the current scope, with a node of its own in no list.
 * An untagged type is linked to its body. In GNU C, attributes may follow the
 * keyword, as in struct __attribute__((packed)) S { ... }: the type's, which
 * its node keeps in attrs. So are those right after a body's '}', as GCC has
 * it, as in the kernel's struct S { ... } __packed;, even where declarators
 * follow them. Where no node is made, a type only named, GCC ignores them,
 * and so does chk.
 */
static struct type *parse_tag_specifier(struct parser *p, struct node **def)
{
    enum type_kind kind;
    struct token tag;
    struct type *type;
    struct node *n, *attrs = NULL, **tail;
    struct symbol *sym;

    if (p->tok.kind == TOK_ENUM)
        kind = TY_ENUM;
    else if (p->tok.kind == TOK_UNION)
        kind = TY_UNION;
    else
        kind = TY_STRUCT;
    advance(p);             /* the keyword: see is_tag_start() */
    if (p->tok.kind == TOK_ATTRIBUTE)   /* a keyword in GNU C only */
        attrs = parse_attributes(p);
    tag = p->tok;
    if (!accept(p, TOK_IDENT))
        tag.len = 0;
    type = tagged_type(kind, tag);
    if (tag.len == 0 && p->tok.kind != TOK_LBRACE) {
        expected(p, "identifier or '{'");
        type->decl = new_tag_node(type);
        return type;
    }
    if (p->tok.kind != TOK_LBRACE && p->tok.kind != TOK_SEMI) {
        sym = lookup_in(p, tag, 1);
        if (sym != NULL)
            type->decl = sym->decl;
        else
            declare_tag(p, new_tag_node(type), type);
        return type;
    }
    n = new_tag_node(type);
    n->attrs = attrs;
    if (tag.len > 0)
        declare_tag(p, n, type);
    else
        type->decl = n;
    if (!accept(p, TOK_LBRACE)) {
        if (def != NULL)    /* struct S; */
            *def = n;
        return type;
    }
    n->has_body = 1;
    if (kind != TY_ENUM)
        n->pack = p->pp.pack;   /* the #pragma pack in effect, read before the '{' */
    n->lhs = kind == TY_ENUM ? parse_enum_body(p) : parse_struct_body(p);
    expect(p, TOK_RBRACE);
    if (p->tok.kind == TOK_ATTRIBUTE) {     /* a keyword in GNU C only */
        for (tail = &n->attrs; *tail != NULL; tail = &(*tail)->next)
            ;
        *tail = parse_attributes(p);
    }
    if (def != NULL)
        *def = n;
    return type;
}

static struct node *parse_expression(struct parser *p);

/*
 * typeof-specifier:
 *     ('typeof' | '__typeof_unqual__') '(' (type-name | expression) ')'
 *
 * GNU C's typeof names the type in its parentheses, or the type of the
 * expression there, and is a whole set of specifiers, as a typedef name is:
 * only qualifiers may come with it. The spellings typeof, __typeof and
 * __typeof__ keep the type's qualifiers; __typeof_unqual and __typeof_unqual__
 * drop them. A struct body written in a type name goes to *def, as one in the
 * specifiers would. The current token is the keyword.
 *
 * An expression's type is the semantic phase's to know: the parser makes a
 * placeholder, which holds the expression (see typeof_type). So it takes
 * typeof (f) g for an object, even if f is a function.
 */
static struct type *parse_typeof_specifier(struct parser *p, struct node **def)
{
    struct node *n;
    struct type *t;
    int unqual = p->tok.kind == TOK_TYPEOF_UNQUAL;

    advance(p);
    expect(p, TOK_LPAREN);
    if (!is_type_start(p)) {
        t = typeof_type(parse_expression(p), unqual);
        expect(p, TOK_RPAREN);
        return t;
    }
    n = parse_type_name(p);
    expect(p, TOK_RPAREN);
    if (def != NULL && n->def != NULL)
        *def = n->def;
    return unqual ? without_quals(n->type) : n->type;
}

/*
 * Makes a node of the given kind (var or typedef) for one declarator, and
 * declares the name at once, before an initializer or the next declarator.
 * base is the type the specifiers named; each declarator adds its own stars
 * and suffixes, so in int *a, b only a is a pointer. The name's scope begins
 * after its whole declarator, so a size can't refer to the name itself.
 *
 * A var whose type is a function is a func node instead, wherever it is
 * declared: its type is the return type, and lhs the parameters.
 */
static struct node *parse_declarator(struct parser *p, enum node_kind kind, struct type *base)
{
    struct node *n;

    n = new_node(kind);
    parse_leading_declarator_attributes(p, n);
    n->type = parse_declarator_type(p, base, &n->tok, NAME_REQUIRED);
    declare(p, n);
    if (kind == NODE_VAR && n->type->kind == TY_FUNC) {
        n->kind = NODE_FUNC;
        n->lhs = n->type->params;
        n->type = n->type->base;
    }
    return n;
}

/*
 * type-name:
 *     type-specifiers abstract-declarator
 *
 * A type with no name to declare, as in sizeof (int *) or (int (*)[3]) p.
 * The result is a type node. A struct, union or enum body written in it goes
 * to the node's def, as it would before a declaration's declarators.
 */
static struct node *parse_type_name(struct parser *p)
{
    struct node *n;
    struct type *base;
    struct token start;

    n = new_node(NODE_TYPE);
    start = p->tok;
    base = parse_type_specifiers(p, &n->def, NULL, NULL, &n->attrs);
    reject_auto_type(p, base, start);
    n->type = parse_declarator_type(p, base, NULL, NAME_NONE);
    return n;
}

static struct node *parse_assignment_expression(struct parser *p);
static struct node *parse_sizeof_operand(struct parser *p);
static struct node *parse_cast_expression(struct parser *p);

/*
 * string:
 *     string-literal+
 *
 * Adjacent string literals are one string. A single literal is a string leaf;
 * several become a string node whose children are the pieces, in order. They
 * are joined only after their escapes are read, so "\x4" "1" is not "\x41".
 * The current token is the first literal.
 */
static struct node *parse_string(struct parser *p)
{
    struct node *n, *last;

    expect(p, TOK_STRING);
    last = new_leaf(NODE_STRING, p->prev);
    if (p->tok.kind != TOK_STRING)
        return last;
    n = new_node(NODE_STRING);
    n->lhs = last;
    while (accept(p, TOK_STRING))
        last = last->next = new_leaf(NODE_STRING, p->prev);
    return n;
}

static struct node *parse_initializer(struct parser *p);

/*
 * compound-literal:
 *     '(' type-name ')' '{' initializer-list '}'
 *
 * A compound literal (C99) is an unnamed object of the type, made from the
 * brace list: (struct P) { 1, 2 }. Its caller has read the '(' type-name ')'
 * and found a '{': a cast, a sizeof or a primary expression, as each of them
 * reads a '(' before it knows what follows. type is the type-name's node, which
 * becomes the compound node, with the init node as lhs, and lparen its '(', which
 * it keeps for errors. It is a postfix
 * expression, so the caller applies the postfix operators that may follow:
 * (int[]) { 1, 2 }[0].
 */
static struct node *parse_compound_literal(struct parser *p, struct node *type, struct token lparen)
{
    type->kind = NODE_COMPOUND;
    type->tok = lparen;
    type->lhs = parse_initializer(p);
    return type;
}

/*
 * member-designator:
 *     identifier ('.' identifier | '[' expression ']')*
 *
 * The member that __builtin_offsetof is about, such as a.b[2]: a list of
 * designator nodes, as a designation has, the first for the name it starts
 * with. An index may be any expression, as GCC allows.
 */
static struct node *parse_member_designator(struct parser *p)
{
    struct node *first, *d;
    struct node **tail;     /* where the next designator goes */

    first = new_node(NODE_DESIGNATOR);
    expect(p, TOK_IDENT);
    first->tok = p->prev;
    tail = &first->next;
    while (p->tok.kind == TOK_DOT || p->tok.kind == TOK_LBRACKET) {
        d = new_node(NODE_DESIGNATOR);
        if (accept(p, TOK_DOT)) {
            expect(p, TOK_IDENT);
            d->tok = p->prev;
        } else {
            expect(p, TOK_LBRACKET);
            d->lhs = parse_expression(p);
            expect(p, TOK_RBRACKET);
        }
        *tail = d;
        tail = &d->next;
    }
    return first;
}

/*
 * statement-expression:
 *     '(' compound-statement ')'
 *
 * GNU C's ({ int t = x; t * t; }): its value is that of its last statement,
 * if that is an expression statement. Only a function's body may hold one,
 * which the semantic phase checks. lparen is its '(', already read.
 */
static struct node *parse_statement_expression(struct parser *p, struct token lparen)
{
    struct node *n;

    n = new_leaf(NODE_STMT_EXPR, lparen);
    n->lhs = parse_compound_statement(p);
    expect(p, TOK_RPAREN);
    return n;
}

/*
 * primary-expression:
 *     identifier
 *     number
 *     floating-constant
 *     character-constant
 *     string
 *     '(' expression ')'
 *     statement-expression
 *     compound-literal
 *     '__builtin_va_arg' '(' assignment-expression ',' type-name ')'
 *     '__builtin_offsetof' '(' type-name ',' member-designator ')'
 *     '__builtin_choose_expr' '(' assignment-expression ',' assignment-expression ','
 *         assignment-expression ')'
 *     '__builtin_has_attribute' '(' (type-name | assignment-expression) ',' attribute ')'
 *
 * A compound literal is a postfix expression in C's grammar, but it starts
 * with a '(', so it is read here. A cast can't stand where a primary
 * expression does, as in ++(int) x, so after '(' type-name ')' only a '{' may
 * follow. __builtin_va_arg, GCC's, is what <stdarg.h> makes va_arg(ap, T)
 * into: the next argument of type T from the va_list ap. It takes a type, so
 * it can't be a call, and nor can __builtin_offsetof, which <stddef.h> makes
 * offsetof(T, m) into: where the member m starts in the struct T. GNU C's
 * __builtin_choose_expr is one of its last two operands, as its first, a
 * constant, says: which, the semantic phase works out. GNU C's
 * __builtin_has_attribute asks whether a declaration or a type has an
 * attribute.
 */
static struct node *parse_primary_expression(struct parser *p)
{
    struct node *n;
    struct node *type;      /* the type name of va_arg or offsetof */
    struct symbol *sym;
    struct token lparen;

    if (accept(p, TOK_IDENT)) {
        n = new_leaf(NODE_IDENT, p->prev);
        sym = lookup(p, p->prev);
        if (sym != NULL)
            n->decl = sym->decl;    /* an undeclared name is for the semantic phase */
        return n;
    }
    if (accept(p, TOK_NUMBER) || accept(p, TOK_FLOATCONST))
        return new_leaf(NODE_NUMBER, p->prev);
    if (accept(p, TOK_CHARCONST))
        return new_leaf(NODE_CHAR, p->prev);
    if (p->tok.kind == TOK_STRING)
        return parse_string(p);
    if (accept(p, TOK_BUILTIN_VA_ARG)) {
        expect(p, TOK_LPAREN);
        n = new_node(NODE_VA_ARG);
        n->tok = p->prev;       /* for errors */
        n->lhs = parse_assignment_expression(p);
        expect(p, TOK_COMMA);
        if (!is_type_start(p))
            expected(p, "type");
        type = parse_type_name(p);
        n->type = type->type;
        n->def = type->def;
        expect(p, TOK_RPAREN);
        return n;
    }
    if (accept(p, TOK_GENERIC))
        return parse_generic_selection(p);
    if (accept(p, TOK_HAS_ATTRIBUTE)) {
        n = new_node(NODE_HAS_ATTRIBUTE);
        n->tok = p->prev;       /* for errors */
        expect(p, TOK_LPAREN);
        n->lhs = is_type_start(p) ? parse_type_name(p) : parse_assignment_expression(p);
        expect(p, TOK_COMMA);
        n->rhs = parse_attribute(p);
        expect(p, TOK_RPAREN);
        return n;
    }
    if (accept(p, TOK_CHOOSE_EXPR)) {
        n = new_node(NODE_CHOOSE_EXPR);
        n->tok = p->prev;       /* for errors */
        expect(p, TOK_LPAREN);
        n->lhs = parse_assignment_expression(p);
        expect(p, TOK_COMMA);
        n->rhs = parse_assignment_expression(p);
        expect(p, TOK_COMMA);
        n->els = parse_assignment_expression(p);
        expect(p, TOK_RPAREN);
        return n;
    }
    if (accept(p, TOK_TYPES_COMPATIBLE)) {
        n = new_node(NODE_TYPES_COMPATIBLE);
        n->tok = p->prev;       /* for errors */
        expect(p, TOK_LPAREN);
        n->lhs = parse_builtin_type_name(p);
        expect(p, TOK_COMMA);
        n->rhs = parse_builtin_type_name(p);
        expect(p, TOK_RPAREN);
        return n;
    }
    if (accept(p, TOK_BUILTIN_OFFSETOF)) {
        expect(p, TOK_LPAREN);
        n = new_node(NODE_OFFSETOF);
        n->tok = p->prev;       /* for errors */
        if (!is_type_start(p))
            expected(p, "type");
        type = parse_type_name(p);
        n->type = type->type;
        n->def = type->def;
        expect(p, TOK_COMMA);
        n->lhs = parse_member_designator(p);
        expect(p, TOK_RPAREN);
        return n;
    }
    if (accept(p, TOK_LPAREN)) {
        lparen = p->prev;
        if (p->tok.kind == TOK_LBRACE && p->pp.options->gnu)
            return parse_statement_expression(p, lparen);
        if (is_type_start(p)) {
            n = parse_type_name(p);
            expect(p, TOK_RPAREN);
            if (p->tok.kind != TOK_LBRACE)
                expected(p, "'{'");
            return parse_compound_literal(p, n, lparen);
        }
        n = parse_expression(p);
        expect(p, TOK_RPAREN);
        return n;
    }
    expected(p, "expression");
    return new_leaf(NODE_NUMBER, p->tok);   /* any node will do, for the caller to go on with */
}

/*
 * argument-list:
 *     assignment-expression (',' assignment-expression)*
 */
static struct node *parse_argument_list(struct parser *p)
{
    struct node *first, *last;

    first = last = parse_assignment_expression(p);
    while (accept(p, TOK_COMMA))
        last = last->next = parse_assignment_expression(p);
    return first;
}

/*
 * postfix-operators:
 *     ('[' expression ']' | '(' argument-list? ')' | ('.' | '->') identifier | '++' | '--')*
 *
 * The brackets enclose the index, so it may be any expression, commas and
 * all. a[i][j] indexes a[i]: like the others, these operators apply left to
 * right, so s.a[i].b takes b from the element a[i] of s. The name after a '.'
 * or '->' is not looked up: each struct has its own members, and which struct s is
 * is for the semantic phase to know.
 *
 * Applies the postfix operators that follow the operand n, which the caller
 * has already parsed. It is split out of parse_postfix_expression for a caller
 * that must consume a '(' before it knows whether a parenthesized expression
 * or a type follows, as in sizeof (x)++ and sizeof (int).
 */
static struct node *parse_postfix_operators(struct parser *p, struct node *n)
{
    struct node *call, *sub;
    struct token op;

    for (;;) {
        if (accept(p, TOK_LBRACKET)) {
            sub = new_leaf(NODE_INDEX, p->prev);    /* the [, for errors */
            sub->lhs = n;
            sub->rhs = parse_expression(p);
            expect(p, TOK_RBRACKET);
            n = sub;
        } else if (accept(p, TOK_LPAREN)) {
            call = new_leaf(NODE_CALL, p->prev);    /* the (, for errors */
            call->lhs = n;
            if (p->tok.kind != TOK_RPAREN)
                call->rhs = parse_argument_list(p);
            expect(p, TOK_RPAREN);
            n = call;
        } else if (accept(p, TOK_DOT) || accept(p, TOK_ARROW)) {
            sub = new_node(p->prev.kind == TOK_DOT ? NODE_DOT : NODE_ARROW);
            sub->lhs = n;
            expect(p, TOK_IDENT);
            sub->tok = p->prev;
            n = sub;
        } else if (accept(p, TOK_INC) || accept(p, TOK_DEC)) {
            op = p->prev;
            n = new_op(NODE_POSTFIX, op, n, NULL);
        } else {
            return n;
        }
    }
}

/*
 * postfix-expression:
 *     primary-expression postfix-operators
 */
static struct node *parse_postfix_expression(struct parser *p)
{
    return parse_postfix_operators(p, parse_primary_expression(p));
}

/*
 * unary-expression:
 *     postfix-expression
 *     ('++' | '--') unary-expression
 *     ('&' | '*' | '-' | '+' | '!' | '~') cast-expression
 *     'sizeof' sizeof-operand
 *     '_Alignof' '(' type-name ')'
 *     '_Alignof' sizeof-operand
 *     '__extension__' cast-expression
 *     '&&' identifier
 *
 * A '*' here is a dereference and a '&' takes an address: at the start of an
 * operand neither can be the binary operator, which needs an operand before it.
 * sizeof is a unary operator like the others, though it is spelled as a
 * keyword: sizeof x + 1 is (sizeof x) + 1. C11's _Alignof is one too, of a
 * type name alone: its operand is a type node, as sizeof's may be. In GNU C,
 * where __alignof__ spells it too, it takes whatever sizeof takes, an
 * expression as well, as in __alignof__ x.
 *
 * Most prefix operators take a cast-expression, so -(int) x is fine. ++ and --
 * take only a unary-expression: a cast is never an lvalue anyway.
 *
 * GNU C's &&name is the address of a label, a label_addr node, for a
 * computed goto, goto *p, to jump to: the binary && needs an operand first.
 */
static struct node *parse_unary_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    if (accept(p, TOK_INC) || accept(p, TOK_DEC)) {
        op = p->prev;
        n = parse_unary_expression(p);
        return new_op(NODE_UNARY, op, n, NULL);
    }
    if (accept(p, TOK_AMP) || accept(p, TOK_STAR) || accept(p, TOK_MINUS) || accept(p, TOK_PLUS) ||
        accept(p, TOK_BANG) || accept(p, TOK_TILDE)) {
        op = p->prev;
        n = parse_cast_expression(p);
        return new_op(NODE_UNARY, op, n, NULL);
    }
    if (accept(p, TOK_SIZEOF)) {
        op = p->prev;
        return new_op(NODE_UNARY, op, parse_sizeof_operand(p), NULL);
    }
    if (accept(p, TOK_ALIGNOF)) {
        op = p->prev;
        if (p->pp.options->gnu)
            return new_op(NODE_UNARY, op, parse_sizeof_operand(p), NULL);
        expect(p, TOK_LPAREN);
        if (!is_type_start(p))
            expected(p, "type name");
        n = parse_type_name(p);
        expect(p, TOK_RPAREN);
        return new_op(NODE_UNARY, op, n, NULL);
    }
    if (accept(p, TOK_EXTENSION))       /* see skip_extension: it makes no node */
        return parse_cast_expression(p);
    if (p->pp.options->gnu && accept(p, TOK_ANDAND)) {
        n = new_node(NODE_LABEL_ADDR);
        expect(p, TOK_IDENT);
        n->tok = p->prev;
        return n;
    }
    return parse_postfix_expression(p);
}

/*
 * sizeof-operand:
 *     '(' type-name ')'
 *     unary-expression
 *
 * A '{' after the ')' makes the type-name the start of a compound literal, an
 * operand like any other: sizeof (int) { 1 } is the size of that object.
 *
 * Both may start with '(', and one token of lookahead can't see past it. So
 * the '(' is consumed first, and the token after it decides: a type starts a
 * type-name, anything else a parenthesized expression. That expression is
 * only the start of the operand, and postfix operators may follow it:
 * sizeof (x)++ is sizeof ((x)++).
 */
static struct node *parse_sizeof_operand(struct parser *p)
{
    struct node *n;
    struct token lparen;

    if (!accept(p, TOK_LPAREN)) {
        if (is_type_start(p))
            error(p, "a type after sizeof must be in parentheses");
        return parse_unary_expression(p);
    }
    lparen = p->prev;
    if (p->tok.kind == TOK_LBRACE && p->pp.options->gnu)
        return parse_postfix_operators(p, parse_statement_expression(p, lparen));
    if (is_type_start(p)) {
        n = parse_type_name(p);
        expect(p, TOK_RPAREN);
        if (p->tok.kind == TOK_LBRACE)      /* sizeof (int) { 1 }: the size of a compound literal */
            return parse_postfix_operators(p, parse_compound_literal(p, n, lparen));
        return n;
    }
    n = parse_expression(p);
    expect(p, TOK_RPAREN);
    return parse_postfix_operators(p, n);
}

/*
 * cast-expression:
 *     '(' type-name ')' cast-expression
 *     unary-expression
 *
 * As with sizeof, the '(' is consumed first and the token after it decides: a
 * type starts a cast, anything else a parenthesized expression, which postfix
 * operators may follow. So (T) - 1 is a cast of -1, while (x) - 1 is a
 * subtraction. The type-name's node becomes the cast node, its type the type
 * cast to. A '{' after the ')' starts a compound literal instead (C99).
 */
static struct node *parse_cast_expression(struct parser *p)
{
    struct node *n;
    struct token lparen;

    if (!accept(p, TOK_LPAREN))
        return parse_unary_expression(p);
    lparen = p->prev;
    if (p->tok.kind == TOK_LBRACE && p->pp.options->gnu)
        return parse_postfix_operators(p, parse_statement_expression(p, lparen));
    if (is_type_start(p)) {
        n = parse_type_name(p);
        expect(p, TOK_RPAREN);
        if (p->tok.kind == TOK_LBRACE)      /* not a cast: no expression starts with '{' */
            return parse_postfix_operators(p, parse_compound_literal(p, n, lparen));
        n->kind = NODE_CAST;
        n->tok = lparen;                    /* for errors */
        n->lhs = parse_cast_expression(p);
        return n;
    }
    n = parse_expression(p);
    expect(p, TOK_RPAREN);
    return parse_postfix_operators(p, n);
}

/*
 * The binary levels below all share one shape. The operator is saved in op
 * first: in new_op(..., p->prev, n, parse_x(p)) C may evaluate parse_x(p)
 * before reading p->prev, which by then is some later token.
 */

/*
 * multiplicative-expression:
 *     cast-expression (('*' | '/' | '%') cast-expression)*
 */
static struct node *parse_multiplicative_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_cast_expression(p);
    while (accept(p, TOK_STAR) || accept(p, TOK_SLASH) || accept(p, TOK_PERCENT)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_cast_expression(p));
    }
    return n;
}

/*
 * additive-expression:
 *     multiplicative-expression (('+' | '-') multiplicative-expression)*
 */
static struct node *parse_additive_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_multiplicative_expression(p);
    while (accept(p, TOK_PLUS) || accept(p, TOK_MINUS)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_multiplicative_expression(p));
    }
    return n;
}

/*
 * shift-expression:
 *     additive-expression (('<<' | '>>') additive-expression)*
 */
static struct node *parse_shift_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_additive_expression(p);
    while (accept(p, TOK_SHL) || accept(p, TOK_SHR)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_additive_expression(p));
    }
    return n;
}

/*
 * relational-expression:
 *     shift-expression (('<' | '>' | '<=' | '>=') shift-expression)*
 */
static struct node *parse_relational_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_shift_expression(p);
    while (accept(p, TOK_LT) || accept(p, TOK_GT) || accept(p, TOK_LE) || accept(p, TOK_GE)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_shift_expression(p));
    }
    return n;
}

/*
 * equality-expression:
 *     relational-expression (('==' | '!=') relational-expression)*
 */
static struct node *parse_equality_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_relational_expression(p);
    while (accept(p, TOK_EQ) || accept(p, TOK_NE)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_relational_expression(p));
    }
    return n;
}

/*
 * and-expression:
 *     equality-expression ('&' equality-expression)*
 */
static struct node *parse_and_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_equality_expression(p);
    while (accept(p, TOK_AMP)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_equality_expression(p));
    }
    return n;
}

/*
 * exclusive-or-expression:
 *     and-expression ('^' and-expression)*
 */
static struct node *parse_exclusive_or_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_and_expression(p);
    while (accept(p, TOK_CARET)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_and_expression(p));
    }
    return n;
}

/*
 * inclusive-or-expression:
 *     exclusive-or-expression ('|' exclusive-or-expression)*
 */
static struct node *parse_inclusive_or_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_exclusive_or_expression(p);
    while (accept(p, TOK_PIPE)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_exclusive_or_expression(p));
    }
    return n;
}

/*
 * logical-and-expression:
 *     inclusive-or-expression ('&&' inclusive-or-expression)*
 */
static struct node *parse_logical_and_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_inclusive_or_expression(p);
    while (accept(p, TOK_ANDAND)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_inclusive_or_expression(p));
    }
    return n;
}

/*
 * logical-or-expression:
 *     logical-and-expression ('||' logical-and-expression)*
 */
static struct node *parse_logical_or_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_logical_and_expression(p);
    while (accept(p, TOK_OROR)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_logical_and_expression(p));
    }
    return n;
}

/*
 * conditional-expression:
 *     logical-or-expression ('?' expression ':' conditional-expression)?
 *     logical-or-expression '?' ':' conditional-expression     (GNU C)
 *
 * The middle operand is a full expression, since '?' and ':' bracket it.
 * The last one recurses, so a ? b : c ? d : e is a ? b : (c ? d : e). In GNU
 * C, the middle one may be left out, and rhs is then NULL: a ?: b is a if a
 * isn't 0, else b, with a evaluated once.
 */
static struct node *parse_conditional_expression(struct parser *p)
{
    struct node *n, *cond;

    n = parse_logical_or_expression(p);
    if (!accept(p, TOK_QUESTION))
        return n;
    cond = new_node(NODE_COND);
    cond->tok = p->prev;        /* the '?', for the semantic phase's errors */
    cond->lhs = n;
    if (p->tok.kind != TOK_COLON || !p->pp.options->gnu)
        cond->rhs = parse_expression(p);
    expect(p, TOK_COLON);
    cond->els = parse_conditional_expression(p);
    return cond;
}

/*
 * assignment-operator: one of
 *     '=' '+=' '-=' '*=' '/=' '%=' '&=' '^=' '|=' '<<=' '>>='
 */
static int is_assignment_operator(struct parser *p)
{
    switch (p->tok.kind) {
    case TOK_ASSIGN:
    case TOK_PLUS_ASSIGN:
    case TOK_MINUS_ASSIGN:
    case TOK_STAR_ASSIGN:
    case TOK_SLASH_ASSIGN:
    case TOK_PERCENT_ASSIGN:
    case TOK_AMP_ASSIGN:
    case TOK_CARET_ASSIGN:
    case TOK_PIPE_ASSIGN:
    case TOK_SHL_ASSIGN:
    case TOK_SHR_ASSIGN:
        return 1;
    default:
        return 0;
    }
}

/*
 * assignment-expression:
 *     conditional-expression
 *     unary-expression assignment-operator assignment-expression
 *
 * One token of lookahead can't tell which comes, so a conditional-expression
 * is read first, and if an assignment operator follows, it was the left
 * operand. Whether it may be assigned to, an lvalue, is for the semantic
 * phase, which reports a + 1 = 2 as it reports RED = 1.
 */
static struct node *parse_assignment_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_conditional_expression(p);
    if (!is_assignment_operator(p))
        return n;
    advance(p);
    op = p->prev;
    return new_op(NODE_ASSIGN, op, n, parse_assignment_expression(p));
}

/*
 * expression:
 *     assignment-expression (',' assignment-expression)*
 *
 * Where a comma already means something else (between arguments, and later
 * between declarators), the grammar asks for an assignment-expression instead.
 */
static struct node *parse_expression(struct parser *p)
{
    struct node *n;
    struct token op;

    n = parse_assignment_expression(p);
    while (accept(p, TOK_COMMA)) {
        op = p->prev;
        n = new_op(NODE_BINARY, op, n, parse_assignment_expression(p));
    }
    return n;
}

static struct node *parse_declaration(struct parser *p);

/*
 * for-part:
 *     expression? end
 *
 * One part of a for header, up to and including end (';' or ')').
 * A missing part becomes an empty node, so the dump shows which one it was.
 */
static struct node *parse_for_part(struct parser *p, enum token_kind end)
{
    struct node *n;

    if (p->tok.kind == end) {
        n = new_node(NODE_EMPTY);
    } else {
        n = new_node(NODE_EXPR);
        n->lhs = parse_expression(p);
    }
    expect(p, end);
    return n;
}

/*
 * for-init:
 *     declaration
 *     for-part
 *
 * The first part of a for header may be a declaration (C99): for (int i = 0;
 * ...). It reads its own ';'. Its nodes go in a decl node, so the header keeps
 * its three parts. The header is a scope of its own, which began at outer.
 *
 * Only objects may be declared there (C99 6.8.5p3), which is for the semantic
 * phase; but a tag declared by a mention, as struct S *p with no S in scope,
 * has a node in no list, where that phase can't see it. So the decl node's def
 * is the first thing the header declares that is no object: a tag, an
 * enumerator, a typedef or a function, or NULL.
 */
static struct node *parse_for_init(struct parser *p, struct symbol *outer)
{
    struct node *n;
    struct symbol *sym;

    if (!is_declaration_start(p))
        return parse_for_part(p, TOK_SEMI);
    n = new_node(NODE_DECL);
    n->lhs = parse_declaration(p);
    for (sym = p->symbols; sym != outer; sym = sym->next) {    /* newest first: the first is found last */
        if (sym->decl->kind != NODE_VAR)   /* a tag's is its struct, union or enum node */
            n->def = sym->decl;
    }
    return n;
}

/*
 * asm-operand:
 *     ('[' identifier ']')? string '(' expression ')'
 *
 * An operand of an asm statement, as an asm_output or an asm_input node, its
 * kind: a constraint, which says where the value goes, such as "=r" or "m",
 * and the expression. The [name] lets the template say %[name] for %0.
 */
static struct node *parse_asm_operand(struct parser *p, enum node_kind kind)
{
    struct node *n;

    n = new_node(kind);
    n->tok = p->tok;
    n->tok.len = 0;
    if (accept(p, TOK_LBRACKET)) {
        expect(p, TOK_IDENT);
        n->tok = p->prev;
        expect(p, TOK_RBRACKET);
    }
    if (p->tok.kind != TOK_STRING)
        expected(p, "a string literal, the constraint of an 'asm' operand");
    n->lhs = parse_string(p);
    expect(p, TOK_LPAREN);
    n->rhs = parse_expression(p);
    expect(p, TOK_RPAREN);
    return n;
}

/*
 * The operands of one section of an asm statement after its ':', of the given
 * kind, appended at *tail; returns where the next ones go. A section may be
 * empty, but not end in a comma.
 */
static struct node **parse_asm_operands(struct parser *p, struct node **tail, enum node_kind kind)
{
    if (p->tok.kind != TOK_STRING && p->tok.kind != TOK_LBRACKET)
        return tail;
    do {
        if (kind == NODE_ASM_CLOBBER) {
            *tail = new_node(NODE_ASM_CLOBBER);
            if (p->tok.kind != TOK_STRING)
                expected(p, "a string literal, what 'asm' changes");
            (*tail)->lhs = parse_string(p);
        } else {
            *tail = parse_asm_operand(p, kind);
        }
        tail = &(*tail)->next;
    } while (accept(p, TOK_COMMA));
    return tail;
}

/*
 * asm-statement:
 *     'asm' asm-qualifier* '(' string (':' asm-operand-list (':' asm-operand-list (':' asm-clobbers
 *         (':' asm-labels)?)?)?)? ')' ';'
 *
 * asm-qualifier:
 *     'volatile'
 *     'inline'
 *     'goto'
 *
 * asm-operand-list:
 *     (asm-operand (',' asm-operand)*)?
 *
 * asm-clobbers:
 *     (string (',' string)*)?
 *
 * asm-labels:
 *     identifier (',' identifier)*
 *
 * GNU C's asm puts the template, the text of the instructions, in the
 * program; extended asm also gives the outputs it writes, the inputs it
 * reads and what else it changes, each section after a ':', and any may be
 * empty: asm ("" ::: "memory"). asm goto may jump to a label of the
 * function, and lists them all in a fifth section, which it must have and
 * only it may: asm goto ("jmp %l0" :::: out). At file scope, where at_file_scope is 1, it
 * takes no qualifiers, as GCC's doesn't. The meaning of the constraints is
 * the target's, which chk leaves to the compiler.
 */
/*
 * generic-selection:
 *     '_Generic' '(' assignment-expression ',' generic-association (',' generic-association)* ')'
 *
 * generic-association:
 *     type-name ':' assignment-expression
 *     'default' ':' assignment-expression
 *
 * C11's _Generic, whose keyword is consumed: it selects the association whose
 * type the controlling expression's has, or the default, which the semantic
 * phase finds.
 */
static struct node *parse_generic_selection(struct parser *p)
{
    struct node *n, *assoc, **tail;

    n = new_node(NODE_GENERIC);
    n->tok = p->prev;
    expect(p, TOK_LPAREN);
    n->lhs = parse_assignment_expression(p);
    expect(p, TOK_COMMA);
    tail = &n->rhs;
    do {
        assoc = new_node(NODE_GENERIC_ASSOC);
        assoc->tok = p->tok;
        if (!accept(p, TOK_DEFAULT)) {
            if (!is_type_start(p))
                expected(p, "type or 'default'");
            assoc->lhs = parse_type_name(p);
        }
        expect(p, TOK_COLON);
        assoc->rhs = parse_assignment_expression(p);
        *tail = assoc;
        tail = &assoc->next;
    } while (accept(p, TOK_COMMA));
    expect(p, TOK_RPAREN);
    return n;
}

/* Parse the labels of an asm goto, each a node at *tail, as asm-labels says (see parse_asm). */
static void parse_asm_labels(struct parser *p, struct node **tail)
{
    do {
        if (p->tok.kind != TOK_IDENT)
            expected(p, "identifier, a label 'asm goto' may jump to");
        *tail = new_leaf(NODE_ASM_GOTO, p->tok);
        tail = &(*tail)->next;
        advance(p);
    } while (accept(p, TOK_COMMA));
}

static struct node *parse_asm(struct parser *p, int at_file_scope)
{
    struct node *n, **tail;
    int flag, sections = 0;     /* how many ':' it has */

    expect(p, TOK_ASM);
    n = new_node(NODE_ASM);
    n->tok = p->prev;
    while (!at_file_scope && (qualifier_flag(p->tok.kind) != 0 || p->tok.kind == TOK_INLINE ||
        p->tok.kind == TOK_GOTO)) {
        flag = p->tok.kind == TOK_VOLATILE ? ASM_VOLATILE : p->tok.kind == TOK_INLINE ? ASM_INLINE :
            p->tok.kind == TOK_GOTO ? ASM_GOTO : 0;
        if (flag == 0)
            error(p, "'%.*s' is not a qualifier of 'asm'", p->tok.len, p->tok.start);
        if (n->asm_quals & flag)
            error(p, "'asm' is '%.*s' twice", p->tok.len, p->tok.start);
        n->asm_quals |= flag;
        advance(p);
    }
    expect(p, TOK_LPAREN);
    if (p->tok.kind != TOK_STRING)
        expected(p, "a string literal, the template of 'asm'");
    n->lhs = parse_string(p);
    tail = &n->rhs;
    if (accept(p, TOK_COLON)) {
        tail = parse_asm_operands(p, tail, NODE_ASM_OUTPUT);
        if (accept(p, TOK_COLON)) {
            tail = parse_asm_operands(p, tail, NODE_ASM_INPUT);
            if (accept(p, TOK_COLON)) {
                tail = parse_asm_operands(p, tail, NODE_ASM_CLOBBER);
                if ((n->asm_quals & ASM_GOTO) && accept(p, TOK_COLON)) {
                    parse_asm_labels(p, tail);
                    sections = 4;
                }
            }
        }
    }
    if ((n->asm_quals & ASM_GOTO) && sections < 4)
        expected(p, "':', before the labels of 'asm goto'");
    expect(p, TOK_RPAREN);
    expect(p, TOK_SEMI);
    return n;
}

/*
 * attributed-statement:
 *     attribute-specifier+ ';'
 *
 * GNU C: a null statement with attributes, whose attribute-specifiers, attrs,
 * are read already. They say something about the place, as the kernel's
 * fallthrough; does, __attribute__((fallthrough));. chk takes no other
 * statement after attributes: GCC takes none in a block, and after a case
 * label, only some, as the attribute decides.
 */
static struct node *parse_attributed_statement(struct parser *p, struct node *attrs)
{
    struct node *n;

    if (p->tok.kind != TOK_SEMI)
        expected(p, "';' or a declaration after attributes");
    advance(p);
    n = new_node(NODE_EMPTY);
    n->attrs = attrs;
    return n;
}

/*
 * block-item:
 *     declaration
 *     statement
 *     attribute-specifier+ declaration       (GNU C)
 *     attributed-statement                   (GNU C)
 *
 * Attributes may start either. Once they are read, the next token tells: a
 * declaration takes them among its specifiers, as if it had read them
 * itself; anything else is a null statement's.
 */
static struct node *parse_block_item(struct parser *p)
{
    struct node *attrs;

    if (p->tok.kind != TOK_ATTRIBUTE || !p->pp.options->gnu)
        return is_declaration_start(p) ? parse_declaration(p) : parse_statement(p);
    attrs = parse_attributes(p);
    if (!is_declaration_start(p))
        return parse_attributed_statement(p, attrs);
    p->leading_attrs = attrs;
    return parse_declaration(p);
}

/*
 * statement:
 *     compound-statement
 *     ';'
 *     asm-statement
 *     'if' '(' expression ')' statement ('else' statement)?
 *     'while' '(' expression ')' statement
 *     'do' statement 'while' '(' expression ')' ';'
 *     'for' '(' for-init for-part for-part ')' statement
 *     'switch' '(' expression ')' statement
 *     'case' constant-expression ('...' constant-expression)? ':' statement
 *     'default' ':' statement
 *     'break' ';'
 *     'continue' ';'
 *     'goto' identifier ';'
 *     'goto' '*' expression ';'                 (GNU C)
 *     'return' expression? ';'
 *     identifier ':' attribute-specifier* statement
 *     expression ';'
 *
 * A name can start a label or an expression: out: ... or out = 1;. Only the
 * token after the name tells them apart, so this is where peek() is needed.
 * A typedef name can be a label too: is_declaration_start leaves it to us.
 * In GNU C, attributes after a label's ':' are the label's, as the kernel's
 * failed: __maybe_unused has them; '__attribute__' is a keyword only there.
 *
 * A declaration is not a statement, even in C99, where it may stand in a block
 * among statements. Where a statement is required, after a label or as the body
 * of an if or a loop, a declaration is an error: out: int x; and if (c) int x;.
 */
static struct node *parse_statement(struct parser *p)
{
    struct node *n, *range;
    struct symbol *outer;   /* the symbols visible before a for header */

    if (p->tok.kind == TOK_ATTRIBUTE && p->pp.options->gnu)
        return parse_attributed_statement(p, parse_attributes(p));
    if (is_declaration_start(p))
        error(p, "expected a statement, found a declaration");
    switch (p->tok.kind) {
    case TOK_LBRACE:
        n = parse_compound_statement(p);
        break;
    case TOK_SEMI:
        advance(p);
        n = new_node(NODE_EMPTY);
        break;
    case TOK_IF:
        advance(p);
        n = new_node(NODE_IF);
        expect(p, TOK_LPAREN);
        n->lhs = parse_expression(p);
        expect(p, TOK_RPAREN);
        n->rhs = parse_statement(p);
        /* the innermost if that is still open takes the else */
        if (accept(p, TOK_ELSE))
            n->els = parse_statement(p);
        break;
    case TOK_WHILE:
        advance(p);
        n = new_node(NODE_WHILE);
        expect(p, TOK_LPAREN);
        n->lhs = parse_expression(p);
        expect(p, TOK_RPAREN);
        n->rhs = parse_statement(p);
        break;
    case TOK_DO:
        advance(p);
        n = new_node(NODE_DO);
        n->lhs = parse_statement(p);
        expect(p, TOK_WHILE);
        expect(p, TOK_LPAREN);
        n->rhs = parse_expression(p);
        expect(p, TOK_RPAREN);
        expect(p, TOK_SEMI);
        break;
    case TOK_FOR:
        advance(p);
        n = new_node(NODE_FOR);
        outer = begin_scope(p);     /* the header is a scope, which the body is inside */
        expect(p, TOK_LPAREN);
        n->lhs = parse_for_init(p, outer);
        n->lhs->next = parse_for_part(p, TOK_SEMI);
        n->lhs->next->next = parse_for_part(p, TOK_RPAREN);
        n->rhs = parse_statement(p);
        end_scope(p, outer);
        break;
    case TOK_SWITCH:
        advance(p);
        n = new_node(NODE_SWITCH);
        expect(p, TOK_LPAREN);
        n->lhs = parse_expression(p);
        expect(p, TOK_RPAREN);
        n->rhs = parse_statement(p);
        break;
    case TOK_CASE:
        advance(p);
        n = new_leaf(NODE_CASE, p->prev);
        /* a constant-expression, as in an array size: no assignment, no comma */
        n->lhs = parse_conditional_expression(p);
        if (p->pp.options->gnu && accept(p, TOK_ELLIPSIS)) {   /* case 'a' ... 'z': GNU C's range */
            range = new_leaf(NODE_RANGE, p->prev);
            range->lhs = n->lhs;
            range->rhs = parse_conditional_expression(p);
            n->lhs = range;
        }
        expect(p, TOK_COLON);
        n->rhs = parse_statement(p);
        break;
    case TOK_DEFAULT:
        advance(p);
        n = new_leaf(NODE_DEFAULT, p->prev);
        expect(p, TOK_COLON);
        n->lhs = parse_statement(p);
        break;
    case TOK_BREAK:
        advance(p);
        n = new_leaf(NODE_BREAK, p->prev);     /* the keyword, where the semantic phase reports */
        expect(p, TOK_SEMI);
        break;
    case TOK_CONTINUE:
        advance(p);
        n = new_leaf(NODE_CONTINUE, p->prev);
        expect(p, TOK_SEMI);
        break;
    case TOK_ASM:
        n = parse_asm(p, 0);
        break;
    case TOK_GOTO:
        advance(p);
        if (p->pp.options->gnu && accept(p, TOK_STAR)) {   /* a computed goto, to where the value points */
            n = new_node(NODE_COMPUTED_GOTO);
            n->tok = p->prev;
            n->lhs = parse_expression(p);
            expect(p, TOK_SEMI);
            break;
        }
        n = new_node(NODE_GOTO);
        expect(p, TOK_IDENT);
        n->tok = p->prev;
        expect(p, TOK_SEMI);
        break;
    case TOK_RETURN:
        advance(p);
        n = new_node(NODE_RETURN);
        n->tok = p->prev;       /* the keyword, for the semantic phase's errors */
        if (p->tok.kind != TOK_SEMI)
            n->lhs = parse_expression(p);
        expect(p, TOK_SEMI);
        break;
    default:
        if (p->tok.kind == TOK_IDENT && peek(p).kind == TOK_COLON) {
            advance(p);
            n = new_node(NODE_LABEL);
            n->tok = p->prev;
            expect(p, TOK_COLON);
            if (p->tok.kind == TOK_ATTRIBUTE)   /* GNU C: the label's, as the kernel's out: __maybe_unused */
                n->attrs = parse_attributes(p);
            n->lhs = parse_statement(p);
            break;
        }
        n = new_node(NODE_EXPR);
        n->lhs = parse_expression(p);
        expect(p, TOK_SEMI);
        break;
    }
    return n;
}

/*
 * A declaration with no declarator, struct S; or struct S { ... };, declares
 * only a tag. Only a struct, union or enum allows it: int; declares nothing,
 * and is an error. So does a struct or union with no tag, struct { int x; };,
 * which C99 6.7p2 forbids too: an enum with no tag declares its enumerators.
 * In a struct, such a member is an anonymous one, but members are read by
 * parse_struct_declaration. Returns the node for it: def, the node
 * parse_tag_specifier made, if it made one; or else, as for struct S const;, a
 * node of its own, linked to the tag. Returns NULL if a declarator follows.
 */
static struct node *parse_tag_declaration(struct parser *p, struct type *base, struct node *def)
{
    struct node *n;

    if (!is_tagged(base) || p->tok.kind != TOK_SEMI)
        return NULL;
    if (base->kind != TY_ENUM && base->tag.len == 0)
        error(p, "a %s with no tag and no declarator declares nothing", base->kind == TY_STRUCT ? "struct" : "union");
    advance(p);
    if (def != NULL)
        return def;
    n = new_tag_node(base);
    n->decl = base->decl;
    return n;
}

/*
 * The rest of a declaration whose storage class is typedef, once its
 * specifiers, base, have been read:
 *     typedef-declarator (',' typedef-declarator)* ';'
 *
 * typedef-declarator:
 *     declarator asm-label declarator-attributes
 *
 * typedef is a storage class, so it may stand anywhere among the specifiers:
 * typedef int T, int typedef T and const typedef int T are the same. A typedef
 * takes no initializer and no body. With no name, typedef struct S; declares
 * the tag alone, as struct S; does, which C99 allows: parse_tag_declaration
 * reads it first, and the typedef is of no use, as GCC warns.
 *
 * Returns a list of typedef nodes, one per declarator, after def, the node of
 * a struct defined in the specifiers. As with vars, each declarator has its own
 * stars, so in typedef int T, *P only P is a pointer. Each name is declared as
 * soon as its declarator is parsed, before the ';'.
 */
static struct node *parse_typedef_declarators(struct parser *p, struct type *base, struct node *def, int is_inline)
{
    struct node *first, *last;

    reject_auto_type(p, base, p->tok);
    first = last = parse_declarator(p, NODE_TYPEDEF, base);
    first->is_inline = is_inline;   /* for the semantic phase: only a function may be inline */
    parse_asm_label(p, first);
    parse_declarator_attributes(p, first);
    while (accept(p, TOK_COMMA)) {
        last = last->next = parse_declarator(p, NODE_TYPEDEF, base);
        last->is_inline = is_inline;
        parse_asm_label(p, last);
        parse_declarator_attributes(p, last);
    }
    expect(p, TOK_SEMI);
    return with_definition(def, first);
}

static struct node *parse_initializer(struct parser *p);

/*
 * designation:
 *     designator+ '='
 * designator:
 *     '[' constant-expression ']'
 *     '.' identifier
 *
 * C99: a designation names the element or member that the initializer after
 * it is for, { [2] = 1, .x = 2 }, and a chain of designators goes into nested
 * ones, { .a[1].b = 3 }. Returns a designation node, with the designators as
 * lhs and the initializer as rhs; or, without a designation, the initializer.
 *
 * Neither '.' nor '[' can start an expression (.5 is one number token), so
 * either one at the start of a list item begins a designation.
 */
static struct node *parse_designated_initializer(struct parser *p)
{
    struct node *n, *d;
    struct node **tail;     /* where the next designator goes */

    if (p->tok.kind != TOK_DOT && p->tok.kind != TOK_LBRACKET)
        return parse_initializer(p);
    n = new_node(NODE_DESIGNATION);
    tail = &n->lhs;
    do {
        d = new_node(NODE_DESIGNATOR);
        if (accept(p, TOK_DOT)) {
            expect(p, TOK_IDENT);
            d->tok = p->prev;
        } else {
            expect(p, TOK_LBRACKET);
            d->lhs = parse_conditional_expression(p);
            if (p->pp.options->gnu && accept(p, TOK_ELLIPSIS))
                d->rhs = parse_conditional_expression(p);   /* GNU C: [a ... b], a range of elements */
            expect(p, TOK_RBRACKET);
        }
        *tail = d;
        tail = &d->next;
    } while (p->tok.kind == TOK_DOT || p->tok.kind == TOK_LBRACKET);
    expect(p, TOK_ASSIGN);
    n->rhs = parse_initializer(p);
    return n;
}

/*
 * initializer:
 *     assignment-expression
 *     '{' designation? initializer (',' designation? initializer)* ','? '}'
 *     '{' '}'
 *
 * A brace list makes an init node, with the initializers as a list in lhs;
 * braces inside it make init nodes of their own. The parser doesn't match the
 * braces to the type being initialized: int x = { 1 }; is valid C89, and
 * whether { { 1 } } fits an int[2] is for the semantic phase. A list needs at
 * least one initializer: { } is an error, but in GNU C, where it fills the
 * object with zeros, as C23's does. A comma may follow the last one, so
 * that a list is easy to extend line by line; C89 allows it here, while an
 * enum got one only in C99. A designation may come before each initializer in a
 * list: see parse_designated_initializer.
 */
static struct node *parse_initializer(struct parser *p)
{
    struct node *n;
    struct node **tail;     /* where the next initializer goes */

    if (!accept(p, TOK_LBRACE))
        return parse_assignment_expression(p);
    n = new_node(NODE_INIT);
    n->tok = p->prev;       /* its '{', for the semantic phase's errors */
    if (p->pp.options->gnu && accept(p, TOK_RBRACE))
        return n;
    tail = &n->lhs;
    do {
        *tail = parse_designated_initializer(p);
        tail = &(*tail)->next;
    } while (accept(p, TOK_COMMA) && p->tok.kind != TOK_RBRACE);
    expect(p, TOK_RBRACE);
    return n;
}

/*
 * init-declarator:
 *     declarator asm-label declarator-attributes ('=' initializer)?
 *
 * The same in a block and at file scope. A function can't have an initializer.
 * C89 makes that a constraint, but the parser must decide it: a func node keeps
 * its parameters in lhs, where a var keeps its initializer.
 *
 * An initializer is an assignment-expression, not an expression: a comma
 * starts the next declarator, so int x = 1, y; declares two names. In a brace
 * list, the comma separates the initializers in the same way.
 *
 * The storage class of the declaration, if any, and its inline go on each
 * declarator's node.
 */
static struct node *parse_auto_declarator(struct parser *p, struct type *base, struct token storage,
    int is_inline);

static struct node *parse_init_declarator(struct parser *p, struct type *base, struct token storage,
    int is_inline)
{
    struct node *var;

    if (is_auto_type(base))
        return parse_auto_declarator(p, base, storage, is_inline);
    var = parse_declarator(p, NODE_VAR, base);
    var->storage = storage;
    var->is_inline = is_inline;
    parse_asm_label(p, var);
    parse_declarator_attributes(p, var);
    if (var->kind == NODE_FUNC && p->tok.kind == TOK_ASSIGN)
        error(p, "a function can't be initialized");
    if (accept(p, TOK_ASSIGN))
        var->lhs = parse_initializer(p);
    return var;
}

/* A type name that a built-in takes as an operand, where an expression may not go. */
static struct node *parse_builtin_type_name(struct parser *p)
{
    if (!is_type_start(p))
        expected(p, "type");
    return parse_type_name(p);
}

/*
 * auto-declarator:
 *     identifier asm-label declarator-attributes '=' assignment-expression
 *
 * GNU C's __auto_type x = e declares one object, x, whose type is e's,
 * converted as a value is, which the semantic phase fills in: base is the
 * placeholder, whose expression the initializer is. The name is declared
 * after it, as GCC does, so __auto_type x = x + 1 means an x further out.
 */
static struct node *parse_auto_declarator(struct parser *p, struct type *base, struct token storage,
    int is_inline)
{
    struct node *var;

    var = new_node(NODE_VAR);
    var->type = parse_declarator_type(p, base, &var->tok, NAME_REQUIRED);
    if (!is_auto_type(var->type))
        error_at(p, var->tok, "'__auto_type' declares a name alone, with no '*', '[' or '(' around it");
    var->storage = storage;
    var->is_inline = is_inline;
    parse_asm_label(p, var);
    parse_declarator_attributes(p, var);
    if (!accept(p, TOK_ASSIGN))
        error_at(p, var->tok, "'__auto_type' needs an object declared with an initializer");
    if (p->tok.kind == TOK_LBRACE)
        expected(p, "an expression, as '__auto_type' takes no brace list");
    var->lhs = parse_assignment_expression(p);
    var->type->expr = var->lhs;
    declare(p, var);
    if (p->tok.kind == TOK_COMMA)
        error(p, "'__auto_type' declares one object, not several");
    return var;
}

/*
 * static-assert-declaration:
 *     '_Static_assert' '(' constant-expression ',' string ')' ';'
 *
 * C11's assertion, which the semantic phase checks: a static_assert node.
 * It is a declaration that declares nothing, so it goes wherever one may: at
 * file scope, in a block or a for header, and among the members of a struct or
 * union (C11 6.7, 6.7.2.1). C23 and GNU C may leave out the message; C11 may
 * not, and nor does chk.
 */
static struct node *parse_static_assert(struct parser *p)
{
    struct node *n;

    expect(p, TOK_STATIC_ASSERT);
    n = new_node(NODE_STATIC_ASSERT);
    n->tok = p->prev;
    expect(p, TOK_LPAREN);
    n->lhs = parse_conditional_expression(p);
    expect(p, TOK_COMMA);
    if (p->tok.kind != TOK_STRING)
        expected(p, "a string literal, the message of '_Static_assert'");
    n->rhs = parse_string(p);
    expect(p, TOK_RPAREN);
    expect(p, TOK_SEMI);
    return n;
}

/*
 * declaration:
 *     type-specifiers init-declarator (',' init-declarator)* ';'
 *     type-specifiers ';'
 *     static-assert-declaration
 *
 * The specifiers include the storage class. A lone tag is looked for first,
 * typedef or not, as typedef struct S; declares only S; then a typedef is read
 * by parse_typedef_declarators.
 *
 * Returns a list of var or typedef nodes, one per declarator, chained
 * through next. A declaration with no declarator must declare a tag, and makes
 * a struct node (see parse_tag_declaration).
 *
 * This is a declaration in a block, so a function declared here may not have a
 * body. Any declarator followed by a '{' ends the list, so only the last one
 * needs checking.
 */
static struct node *parse_declaration(struct parser *p)
{
    struct node *first, *last, *def, *attrs;
    struct type *base;
    struct token storage;
    int is_inline;

    if (p->tok.kind == TOK_STATIC_ASSERT)
        return parse_static_assert(p);
    base = parse_type_specifiers(p, &def, &storage, &is_inline, &attrs);
    first = parse_tag_declaration(p, base, def);
    if (first != NULL)
        return first;
    if (is_typedef(storage)) {
        first = parse_typedef_declarators(p, base, def, is_inline);
        add_attributes(first, attrs);
        return first;
    }
    first = last = parse_init_declarator(p, base, storage, is_inline);
    while (accept(p, TOK_COMMA))
        last = last->next = parse_init_declarator(p, base, storage, is_inline);
    if (last->kind == NODE_FUNC && p->tok.kind == TOK_LBRACE)
        error(p, "a function can't be defined inside another function");
    expect(p, TOK_SEMI);
    add_attributes(first, attrs);
    return with_definition(def, first);
}

/*
 * compound-statement:
 *     '{' label-declaration* (extension block-item)* '}'
 *
 * label-declaration:
 *     '__label__' identifier (',' identifier)* ';'
 *
 * A block is a scope: the names declared in it are forgotten at its '}'.
 * Declarations and statements may come in any order (C99); C89 wanted the
 * declarations first. The block keeps them in one list, in source order. In
 * GNU C it may start with local labels, label_decl nodes first in the list,
 * which the semantic phase gives their own labels in the block: then at
 * least one item must follow, as GCC has it.
 */
static struct node *parse_compound_statement(struct parser *p)
{
    struct node *block;
    struct node **tail;     /* where the next item of the list goes */
    struct symbol *outer;   /* the symbols visible before the block */
    struct item_start start;
    int recovered = 0;

    outer = begin_scope(p);
    block = new_node(NODE_BLOCK);
    tail = &block->lhs;
    expect(p, TOK_LBRACE);
    while (p->pp.options->gnu && accept(p, TOK_LABEL)) {
        do {
            if (p->tok.kind != TOK_IDENT)
                expected(p, "identifier, a label '__label__' declares");
            *tail = new_leaf(NODE_LABEL_DECL, p->tok);
            tail = &(*tail)->next;
            advance(p);
        } while (accept(p, TOK_COMMA));
        expect(p, TOK_SEMI);
        if (p->tok.kind == TOK_RBRACE)
            expected(p, "a declaration or a statement after the labels");
    }
    while (p->tok.kind != TOK_RBRACE && p->tok.kind != TOK_EOF) {
        if (recovered && accept(p, TOK_ELSE))   /* its if was not read as one */
            continue;
        start = begin_item(p);
        skip_extension(p);
        *tail = parse_block_item(p);
        while (*tail != NULL)   /* a declaration may bring several nodes */
            tail = &(*tail)->next;
        if (p->failed) {
            recover(p, start, IN_BLOCK);
            recovered = 1;
        }
    }
    expect(p, TOK_RBRACE);
    end_scope(p, outer);
    return block;
}

/*
 * parameter-declaration:
 *     type-specifiers declarator declarator-attributes
 *     type-specifiers abstract-declarator declarator-attributes
 *
 * A parameter may have a name or not: char *argv[] or char *[]. A name is
 * declared at once, in the parameter scope, so in f(T T, T y) the second
 * parameter's T is no longer a type.
 *
 * The specifiers may hold a storage class, as a declaration's may. C89 allows
 * only register on a parameter (6.7.1), but that is for the semantic phase.
 */
static struct node *parse_parameter_declaration(struct parser *p)
{
    struct node *param, *attrs;
    struct type *base;
    struct token start;

    param = new_node(NODE_PARAM);
    start = p->tok;
    base = parse_type_specifiers(p, &param->def, &param->storage, &param->is_inline, &attrs);
    reject_auto_type(p, base, start);
    param->type = parse_declarator_type(p, base, &param->tok, NAME_OPTIONAL);
    parse_declarator_attributes(p, param);
    add_attributes(param, attrs);
    if (param->tok.len > 0) {
        declare(p, param);
    } else {
        param->tok = start;     /* no name: where the parameter starts, for the semantic phase's errors */
        param->tok.len = 0;
    }
    return param;
}

/*
 * parameter-list:
 *     parameter-declaration (',' parameter-declaration)* (',' '...')?
 *
 * "(void)" is a list with one unnamed parameter of type void.
 *
 * A '...' after the last parameter takes any number of arguments more, as
 * printf's does. It becomes an ellipsis node at the end of the list. C89 and
 * C99 need one parameter before it at least: f(...) is an error (C23 allows
 * it).
 */
static struct node *parse_parameter_list(struct parser *p)
{
    struct node *first, *last;

    first = last = parse_parameter_declaration(p);
    while (accept(p, TOK_COMMA)) {
        if (accept(p, TOK_ELLIPSIS)) {
            last->next = new_node(NODE_ELLIPSIS);
            break;
        }
        last = last->next = parse_parameter_declaration(p);
    }
    return first;
}

/* Declare name as __func__ is, at the '{' that is the current token: see declare_func_name. */
static void declare_func_name_as(struct parser *p, const char *name)
{
    struct node *var;

    var = new_leaf(NODE_VAR, p->tok);
    var->tok.kind = TOK_IDENT;
    var->tok.start = name;
    var->tok.len = (int)strlen(name);
    var->tok.name = name_number(name, var->tok.len);
    var->storage = p->tok;
    var->storage.kind = TOK_STATIC;
    var->storage.start = "static";
    var->storage.len = 6;
    var->type = array_of(qualified(type_basic(TY_CHAR), Q_CONST), NULL);
    var->static_storage = 1;    /* the semantic phase, which sees it in no list, won't set it */
    var->is_func_name = 1;
    declare(p, var);
}

/*
 * Declare __func__ for the body of a function definition, which starts at the
 * current token, its '{'. C99 6.4.2.2 declares it right after that brace, as
 *
 *     static const char __func__[] = "name";
 *
 * with the function's name. It is a var node of its own, placed at the brace,
 * and in no block's list: only the names that mean it are linked to it. Its
 * size and value, the name, are for the semantic phase, when it needs them.
 * GNU C declares __FUNCTION__ and __PRETTY_FUNCTION__ so too, as GCC has them
 * in C: the function's name, as __func__ is.
 */
static void declare_func_name(struct parser *p)
{
    declare_func_name_as(p, "__func__");
    if (p->pp.options->gnu) {
        declare_func_name_as(p, "__FUNCTION__");
        declare_func_name_as(p, "__PRETTY_FUNCTION__");
    }
}

/*
 * external-declaration:
 *     extension type-specifiers declarator compound-statement
 *     extension type-specifiers init-declarator (',' init-declarator)* ';'
 *     extension type-specifiers ';'
 *     extension static-assert-declaration
 *     asm-statement
 *
 * Returns a list of var, func or typedef nodes, or the node for a tag. A
 * typedef is read as in a block, by parse_typedef_declarators.
 *
 * A body may follow only the first declarator, and only if it declares a
 * function: a func node, whose body goes in rhs. Unless a ',' or ';' follows
 * such a declarator, a body must. The first declarator is read as an
 * init-declarator all the same: a variable's initializer comes right after it,
 * and a function's '=' is reported there, before any body is looked for.
 *
 * The parameters' scope closed at their ')', but the body needs them, so they
 * are declared again in a scope that closes after the body, with __func__.
 * That scope is the body's block itself: int f(int x) { int x; } declares x
 * twice in one scope.
 */
static struct node *parse_external_declaration(struct parser *p)
{
    struct node *first, *last, *param, *def, *attrs;
    struct type *base;
    struct token storage;
    int is_inline;
    struct symbol *outer;   /* the symbols visible before the parameters */

    skip_extension(p);
    if (p->tok.kind == TOK_STATIC_ASSERT)
        return parse_static_assert(p);
    if (p->tok.kind == TOK_ASM)
        return parse_asm(p, 1);
    base = parse_type_specifiers(p, &def, &storage, &is_inline, &attrs);
    first = parse_tag_declaration(p, base, def);
    if (first != NULL)
        return first;
    if (is_typedef(storage)) {
        first = parse_typedef_declarators(p, base, def, is_inline);
        add_attributes(first, attrs);
        return first;
    }
    first = parse_init_declarator(p, base, storage, is_inline);
    if (first->kind == NODE_FUNC && first->asm_label != NULL && p->tok.kind == TOK_LBRACE)
        error(p, "a function definition can't have an asm label");
    if (first->kind == NODE_FUNC && first->attrs != NULL && p->tok.kind == TOK_LBRACE)
        error(p, "a function definition has its attributes before its declarator, not after it");
    add_attributes(first, attrs);
    if (first->kind == NODE_FUNC && p->tok.kind != TOK_COMMA && p->tok.kind != TOK_SEMI) {
        outer = begin_scope(p);
        for (param = first->lhs; param != NULL; param = param->next) {
            if (param->tok.len > 0)
                declare(p, param);
        }
        declare_func_name(p);
        p->depth--;     /* the body's block is the parameters' scope (C99 6.2.1), not one inside it */
        first->rhs = parse_compound_statement(p);
        p->depth++;
        end_scope(p, outer);
        return with_definition(def, first);
    }
    last = first;
    while (accept(p, TOK_COMMA)) {
        last = last->next = parse_init_declarator(p, base, storage, is_inline);
        add_attributes(last, attrs);
    }
    expect(p, TOK_SEMI);
    return with_definition(def, first);
}

/*
 * translation-unit:
 *     (external-declaration | gnu-semicolon)* EOF
 *
 * gnu-semicolon:
 *     ';'
 *
 * GNU C takes a ';' that ends no declaration, as a macro may leave one, in
 * KCFI_REFERENCE(f);, and so among a struct's members.
 */
static struct node *parse_translation_unit(struct parser *p)
{
    struct node *unit;
    struct node **tail;     /* where the next item of the list goes */
    struct item_start start;

    unit = new_node(NODE_UNIT);
    tail = &unit->lhs;
    while (p->tok.kind != TOK_EOF) {
        if (p->pp.options->gnu && accept(p, TOK_SEMI))
            continue;
        start = begin_item(p);
        *tail = parse_external_declaration(p);
        while (*tail != NULL)   /* a declaration may bring several nodes */
            tail = &(*tail)->next;
        if (p->failed)
            recover(p, start, IN_FILE);
    }
    return unit;
}

struct node *parse(const char *filename, const char *src, const struct options *options)
{
    struct parser p;

    pp_init(&p.pp, filename, src, options);
    memset(&p.tok, 0, sizeof(p.tok));   /* no token yet, which advance makes p.prev */
    p.has_ahead = 0;
    p.symbols = NULL;
    p.depth = 0;
    p.leading_attrs = NULL;
    p.failed = 0;
    p.ntaken = 0;
    p.parens = 0;
    p.braces = 0;
    p.item = 0;
    p.resumed = -1;
    p.named = NULL;
    p.nnamed = 0;
    predeclare(&p);
    advance(&p);
    return parse_translation_unit(&p);
}
