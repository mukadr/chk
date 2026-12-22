#ifndef PP_H
#define PP_H

#include "options.h"
#include "scanner.h"
#include "target.h"

/* How many lists the macros are spread over: a power of two, so a hash picks one with a mask. */

/* How many lists the paths an #include has tried are spread over, as the macros are. */
#define PATH_BUCKETS 4096

/*
 * What chk knows of a path an #include has tried, so as not to try it again:
 * that no file is there, that the file there is to be read once, by its
 * #pragma once, or that the header there is guarded. A guarded header, read
 * whole, was all one if-section, #ifndef name ... #endif, with nothing outside
 * it: while name is defined, reading it again would add nothing, so it isn't
 * read (see include in pp.c).
 */
struct known_path {
    const char *path;
    int missing;            /* 1 if no file is there */
    int once;               /* 1 if the file there has a #pragma once that was carried out */
    struct token guard;     /* if the header is guarded, the macro its #ifndef tests; len 0 if not */
    struct known_path *next;    /* the next in its list */
};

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
    int has_paste;          /* 1 if the body contains '##' */
};

/*
 * An expansion in progress: tokens to be read before anything after them,
 * the body of a macro with its arguments in place, or an argument being
 * expanded on its own, which has no macro.
 */
struct expansion {
    struct macro *macro;    /* the macro expanded, or NULL for an argument */
    struct token *toks;     /* NULL to read the macro's body directly */
    struct token name;      /* where the macro was used, for that case */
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
    int guard;              /* how it stands as a guarded header: see struct pp */
    struct token guard_name;
    int guard_ifs;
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
    struct macro **macros;  /* the macros defined so far, by the numbers of their names; NULL for no macro */
    int nmacros;            /* the numbers macros has room for */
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
    int guard;              /* how the file being read stands as a guarded header so far: GUARD_ in pp.c */
    struct token guard_name;    /* the name its first #ifndef tests, once that has come */
    int guard_ifs;          /* the if-sections open before that #ifndef */
    struct known_path *paths[PATH_BUCKETS];     /* the paths tried so far, by their hash */
    struct stat *once;      /* the files read so far that had a #pragma once, as the system tells files apart */
    int nonce;
};

char *read_file(const char *path);
void pp_init(struct pp *pp, const char *filename, const char *src, const struct options *options);
void pp_next_token(struct pp *pp, struct token *t);

#endif
