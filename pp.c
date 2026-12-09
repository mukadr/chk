#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "pp.h"

void pp_init(struct pp *pp, const char *filename, const char *src)
{
    scanner_init(&pp->sc, filename, src);
    pp->next = next_token(&pp->sc);
    pp->macros = NULL;
    pp->expanding = NULL;
    pp->pending_bol = 0;
    pp->pending_space = 0;
}

/* realloc, but chk stops if memory runs out. */
static void *grow(void *p, size_t size)
{
    p = realloc(p, size);
    if (p == NULL) {
        fprintf(stderr, "chk: out of memory\n");
        exit(1);
    }
    return p;
}

/* Report an error at token t and stop. */
static void pp_error(struct pp *pp, struct token t, const char *fmt, ...)
{
    va_list ap;

    fprintf(stderr, "%s:%d:%d: error: ", pp->sc.filename, t.line, t.col);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fprintf(stderr, "\n");
    exit(1);
}

/*
 * The scanner's next token. The preprocessor keeps one token read ahead, so
 * that it can see where a line ends: a token that starts a line, or the end
 * of the file, ends the line before it.
 */
static struct token scan(struct pp *pp)
{
    struct token t;

    t = pp->next;
    if (t.kind != TOK_EOF)
        pp->next = next_token(&pp->sc);
    return t;
}

/* Does the line end before the next token? */
static int at_line_end(struct pp *pp)
{
    return pp->next.bol || pp->next.kind == TOK_EOF;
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
    return isalpha((unsigned char)t.start[0]) || t.start[0] == '_';
}

/* The macro named by t, or NULL. */
static struct macro *find_macro(struct pp *pp, struct token t)
{
    struct macro *m;

    for (m = pp->macros; m != NULL; m = m->next) {
        if (same_text(m->name, t))
            return m;
    }
    return NULL;
}

/* The name after #define or #undef, which must be on the directive's line. */
static struct token macro_name(struct pp *pp, struct token directive)
{
    struct token name;

    if (at_line_end(pp))
        pp_error(pp, directive, "'#%.*s' needs a macro name", directive.len, directive.start);
    name = scan(pp);
    if (!is_identifier(name))
        pp_error(pp, name, "a macro name must be an identifier, not '%.*s'", name.len, name.start);
    return name;
}

/*
 * Are two replacement lists the same? A macro may be defined again only with
 * the same list (C99 6.10.3): the same tokens, with whitespace between the
 * same ones, though not as much. Whitespace before the first doesn't count.
 */
static int same_body(struct macro *a, struct macro *b)
{
    int i;

    if (a->nbody != b->nbody)
        return 0;
    for (i = 0; i < a->nbody; i++) {
        if (!same_text(a->body[i], b->body[i]))
            return 0;
        if (i > 0 && a->body[i].space != b->body[i].space)
            return 0;
    }
    return 1;
}

/*
 * control-line:
 *     '#' 'define' identifier replacement-list new-line
 *
 * An object-like macro: the rest of the line is its replacement list, kept
 * as tokens. A '(' right after the name, with no space, would make a
 * function-like macro, which chk doesn't read yet.
 */
static void define(struct pp *pp, struct token directive)
{
    struct macro *m, *old;

    m = grow(NULL, sizeof(*m));
    m->name = macro_name(pp, directive);
    m->body = NULL;
    m->nbody = 0;
    if (!at_line_end(pp) && pp->next.kind == TOK_LPAREN && !pp->next.space)
        pp_error(pp, pp->next, "function-like macros are not supported yet");
    while (!at_line_end(pp)) {
        m->body = grow(m->body, (m->nbody + 1) * sizeof(*m->body));
        m->body[m->nbody++] = scan(pp);
    }
    old = find_macro(pp, m->name);
    if (old != NULL) {
        if (!same_body(old, m))
            pp_error(pp, m->name, "macro '%.*s' redefined differently", m->name.len, m->name.start);
        return;
    }
    m->next = pp->macros;
    pp->macros = m;
}

/*
 * control-line:
 *     '#' 'undef' identifier new-line
 *
 * Forgets a macro. A name that isn't one is fine: there is nothing to forget.
 */
static void undef(struct pp *pp, struct token directive)
{
    struct token name, extra;
    struct macro **link;

    name = macro_name(pp, directive);
    if (!at_line_end(pp)) {
        extra = scan(pp);
        pp_error(pp, extra, "extra tokens after '#undef %.*s'", name.len, name.start);
    }
    for (link = &pp->macros; *link != NULL; link = &(*link)->next) {
        if (same_text((*link)->name, name)) {
            *link = (*link)->next;
            return;
        }
    }
}

/*
 * control-line:
 *     '#' new-line
 *     '#' 'define' ...
 *     '#' 'undef' ...
 *
 * A directive is a line that starts with a '#' (C99 6.10). The '#' has been
 * read. A '#' alone on its line is the null directive, which does nothing.
 * Any other word after the '#' is not a directive chk knows.
 */
static void directive(struct pp *pp)
{
    struct token name;

    if (at_line_end(pp))
        return;
    name = scan(pp);
    if (is_word(name, "define"))
        define(pp, name);
    else if (is_word(name, "undef"))
        undef(pp, name);
    else
        pp_error(pp, name, "invalid preprocessing directive '#%.*s'", name.len, name.start);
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

/*
 * Start expanding m, whose name is the token name: its body is read next.
 * The body's tokens are copied and placed where the name was, so an error in
 * them points at the use of the macro, and the first takes the name's flags,
 * so -E prints the expansion where the name was. An empty body hands the
 * name's flags to whichever token comes next.
 */
static void expand(struct pp *pp, struct macro *m, struct token name)
{
    struct expansion *e;
    int i;

    if (m->nbody == 0) {
        pp->pending_bol |= name.bol;
        pp->pending_space |= name.space;
        return;
    }
    e = grow(NULL, sizeof(*e));
    e->macro = m;
    e->toks = grow(NULL, m->nbody * sizeof(*e->toks));
    for (i = 0; i < m->nbody; i++) {
        e->toks[i] = m->body[i];
        e->toks[i].line = name.line;
        e->toks[i].col = name.col;
    }
    e->toks[0].bol = name.bol;
    e->toks[0].space = name.space;
    e->pos = 0;
    e->next = pp->expanding;
    pp->expanding = e;
}

/*
 * The next token, before macro expansion: from the innermost expansion in
 * progress, or from the file. An expansion that is used up ends here, not when
 * its last token is read, so that while that token is looked at, the macro
 * still counts as being expanded. A '#' that starts a line in the file begins
 * a directive, which is carried out and makes no token; a '#' anywhere else is
 * an ordinary token, for the parser to reject.
 */
static struct token unexpanded_token(struct pp *pp)
{
    struct token t;
    struct expansion *e;

    for (;;) {
        e = pp->expanding;
        if (e != NULL && e->pos == e->macro->nbody) {
            pp->expanding = e->next;
            continue;
        }
        if (e != NULL)
            return e->toks[e->pos++];
        t = scan(pp);
        if (t.kind != TOK_HASH || !t.bol)
            return t;
        directive(pp);
    }
}

/*
 * The next token of the program. A name of a macro is replaced by the
 * macro's body, which is then read in its turn, so a macro inside it is
 * expanded too.
 */
struct token pp_next_token(struct pp *pp)
{
    struct token t;
    struct macro *m;

    for (;;) {
        t = unexpanded_token(pp);
        t.bol |= pp->pending_bol;
        t.space |= pp->pending_space;
        pp->pending_bol = 0;
        pp->pending_space = 0;
        if (t.kind == TOK_EOF || !is_identifier(t))
            return t;
        m = find_macro(pp, t);
        if (m == NULL || is_expanding(pp, m))
            return t;
        expand(pp, m, t);
    }
}
