#ifndef PP_H
#define PP_H

#include "options.h"
#include "scanner.h"
#include "target.h"

/* How many lists the macros are spread over: a power of two, so a hash picks one with a mask. */
#define MACRO_BUCKETS 4096

/*
 * A macro made by #define: its name, its parameters if it is function-like,
 * and the tokens that replace it.
 */
struct macro {
    struct token name;
    int is_function;        /* 1 for #define f(x) ..., even with no parameters */
    int is_variadic;        /* 1 if the parameters end with '...' */
    int is_predefined;      /* 1 for a macro C predefines, such as __STDC__ */
    struct token *params;   /* the parameter names; the '...' is the last, __VA_ARGS__ */
    int nparams;
    struct token *body;     /* the replacement list, as written */
    int nbody;
    struct macro *next;     /* the next macro in the same bucket */
};

/*
 * An expansion in progress: tokens to be read before anything after them,
 * the body of a macro with its arguments in place, or an argument being
 * expanded on its own, which has no macro.
 */
struct expansion {
    struct macro *macro;    /* the macro expanded, or NULL for an argument */
    struct token *toks;     /* placed where the macro was used */
    int ntoks;
    int pos;                /* the next one to read */
    struct expansion *next; /* the expansion this one is inside of, or NULL */
};

/* A file left for one that it includes, to go back to at the end of that one. */
struct include {
    struct scanner sc;      /* where reading stopped in it */
    const char *path;       /* its path: see struct pp */
    int dir;                /* the -I directory it was found in: see struct pp */
    int nifs;               /* the if-sections open at the #include, which the included file can't close */
};

/*
 * The preprocessor (C99 6.10): it sits between the scanner and the parser,
 * takes the scanner's tokens and gives the parser the tokens of the program,
 * with the directives carried out and the macros expanded.
 */
struct pp {
    struct scanner sc;      /* the file being read */
    const char *path;       /* its path, as opened: #line may give sc another name, but not this */
    int dir;                /* the index in include_dirs of the directory it was found in, or -1 */
    const struct options *options;  /* the command line's: its include_dirs are the -I directories */
    struct include *includes;       /* the files that led to it with #include, innermost last */
    int nincludes;
    struct macro *macros[MACRO_BUCKETS];    /* the macros defined so far, by the hash of their names */
    struct token *ifs;      /* the #if, #ifdef, #ifndef or #else of each open if-section, innermost last */
    int nifs;
    struct expansion *expanding;    /* the innermost expansion in progress, or NULL */
    struct token peeked;    /* a token read to look for a '(' and put back */
    int has_peeked;
    int pending_bol;        /* flags of a macro that expanded to nothing, for the next token */
    int pending_space;
    int counter;            /* GNU C's __COUNTER__: the value of its next use */
    const char *base_file;  /* GNU C's __BASE_FILE__: the name of the file chk was given */
    int pack;               /* the #pragma pack in effect: the most a struct's member is aligned to, or 0 */
    int *packs;             /* the values #pragma pack(push) saved, innermost last */
    int npacks;
};

char *read_file(const char *path);
void pp_init(struct pp *pp, const char *filename, const char *src, const struct options *options);
struct token pp_next_token(struct pp *pp);

#endif
