#ifndef BUILTINS_H
#define BUILTINS_H

#include <stddef.h>

/* A GCC built-in, and its prototype in builtins.c's code, or NULL if it is no function chk declares. */
struct builtin {
    const char *name;
    const char *proto;
};

int is_gnu_builtin(const char *name, int len);
const struct builtin *gnu_builtin(size_t i);

#endif
