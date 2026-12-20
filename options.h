#ifndef OPTIONS_H
#define OPTIONS_H

struct target;

/*
 * What the command line asks of the preprocessor and the parser, as main reads
 * it. It lives until chk exits.
 */
struct options {
    const char **include_dirs;      /* the directories of -I options, in order, then a NULL */
    const struct target *target;    /* the machine the program is for */
};

#endif
