#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include "pp.h"

void pp_init(struct pp *pp, const char *filename, const char *src)
{
    scanner_init(&pp->sc, filename, src);
    pp->next = next_token(&pp->sc);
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

/*
 * control-line:
 *     '#' new-line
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
    pp_error(pp, name, "invalid preprocessing directive '#%.*s'", name.len, name.start);
}

/*
 * The next token of the program. A '#' that starts a line begins a
 * directive, which is carried out, and makes no token; a '#' anywhere else is
 * an ordinary token, for the parser to reject.
 */
struct token pp_next_token(struct pp *pp)
{
    struct token t;

    for (;;) {
        t = scan(pp);
        if (t.kind != TOK_HASH || !t.bol)
            return t;
        directive(pp);
    }
}
