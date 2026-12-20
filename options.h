#ifndef OPTIONS_H
#define OPTIONS_H

struct target;

/*
 * What the command line asks of the preprocessor and the parser, as main reads
 * it. It lives until chk exits.
 */
struct options {
    const char **include_dirs;      /* the directories of -I options, in order, then a NULL */
    const char **macros;            /* the -D and -U options, in order, each without its '-', then a NULL:
                                       "Dname", "Dname=value" or "Uname" */
    const char **forced;            /* the files of -include options, in order, then a NULL */
    const struct target *target;    /* the machine the program is for */
    int freestanding;               /* -ffreestanding: there is no C library, as in a kernel (C99 4p6) */
    int gnu;                        /* -std=gnu99 and the like: GNU C, GCC's dialect (ROADMAP.md, "Linux kernel
                                       design") */
    int ms;                         /* -fms-extensions: Microsoft's anonymous members, struct S; and T; */
};

#endif
