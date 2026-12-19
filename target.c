#include <stddef.h>
#include <string.h>
#include "chk.h"
#include "target.h"

/*
 * The macros each target predefines, those of a fixed list that GCC defines
 * for it, and to 1, as GCC does. Headers ask for them, as glibc's choose the
 * layout of a struct by __x86_64__. __CHAR_UNSIGNED__ comes from char_signed:
 * see predefine_target in pp.c.
 */
static const char *const x86_64_linux_macros[] = {
    "__x86_64__ 1", "__x86_64 1", "__amd64__ 1", "__amd64 1", "__LP64__ 1", "_LP64 1",
    "__linux__ 1", "__linux 1", "__gnu_linux__ 1", "__unix__ 1", "__unix 1", "__ELF__ 1",
    NULL
};

static const char *const i386_linux_macros[] = {
    "__i386__ 1", "__i386 1", "__ILP32__ 1", "_ILP32 1",
    "__linux__ 1", "__linux 1", "__gnu_linux__ 1", "__unix__ 1", "__unix 1", "__ELF__ 1",
    NULL
};

static const char *const aarch64_linux_macros[] = {
    "__aarch64__ 1", "__LP64__ 1", "_LP64 1",
    "__linux__ 1", "__linux 1", "__gnu_linux__ 1", "__unix__ 1", "__unix 1", "__ELF__ 1",
    NULL
};

/*
 * The targets chk knows, as GCC lays out their types. The fields are in the
 * order of struct target: short, int, long, long long, pointer, float, double,
 * long double and va_list, each as { size, alignment }, then whether char is
 * signed, size_t, ptrdiff_t and wchar_t.
 */
static const struct target targets[] = {
    {
        "x86_64-linux",
        { 2, 2 }, { 4, 4 }, { 8, 8 }, { 8, 8 }, { 8, 8 }, { 4, 4 }, { 8, 8 }, { 16, 16 }, { 24, 8 },
        1, TY_ULONG, TY_LONG, TY_INT,
        x86_64_linux_macros
    },
    {
        /* long long and double are aligned to 4 in a struct, long double is 12 bytes */
        "i386-linux",
        { 2, 2 }, { 4, 4 }, { 4, 4 }, { 8, 4 }, { 4, 4 }, { 4, 4 }, { 8, 4 }, { 12, 4 }, { 4, 4 },
        1, TY_UINT, TY_INT, TY_LONG,
        i386_linux_macros
    },
    {
        /* plain char is unsigned */
        "aarch64-linux",
        { 2, 2 }, { 4, 4 }, { 8, 8 }, { 8, 8 }, { 8, 8 }, { 4, 4 }, { 8, 8 }, { 16, 16 }, { 32, 8 },
        0, TY_ULONG, TY_LONG, TY_UINT,
        aarch64_linux_macros
    }
};

/* The target named name, or NULL if chk doesn't know it. */
const struct target *find_target(const char *name)
{
    size_t i;

    for (i = 0; i < ARRAY_SIZE(targets); i++) {
        if (strcmp(targets[i].name, name) == 0)
            return &targets[i];
    }
    return NULL;
}

/*
 * The target of the machine chk was built on, as the compiler that built it
 * saw it, or NULL if chk has no entry for it: then a target must be given.
 */
const struct target *default_target(void)
{
#if defined(__x86_64__) && defined(__linux__)
    return find_target("x86_64-linux");
#elif defined(__i386__) && defined(__linux__)
    return find_target("i386-linux");
#elif defined(__aarch64__) && defined(__linux__)
    return find_target("aarch64-linux");
#else
    return NULL;
#endif
}
