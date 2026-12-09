#ifndef PP_H
#define PP_H

#include "scanner.h"

/*
 * The preprocessor (C99 6.10): it sits between the scanner and the parser,
 * takes the scanner's tokens and gives the parser the tokens of the program,
 * with the directives carried out.
 */
/* A macro made by #define: its name, and the tokens that replace it. */
struct macro {
    struct token name;
    struct token *body;     /* the replacement list, as written */
    int nbody;
    struct macro *next;
};

struct pp {
    struct scanner sc;
    struct token next;      /* the scanner's next token, read ahead: see pp.c */
    struct macro *macros;   /* the macros defined so far, newest first */
};

void pp_init(struct pp *pp, const char *filename, const char *src);
struct token pp_next_token(struct pp *pp);

#endif
