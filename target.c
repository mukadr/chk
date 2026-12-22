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

/* as Clang, OpenBSD's compiler, has them there: unix and ELF, but nothing of Linux */
static const char *const x86_64_openbsd_macros[] = {
    "__x86_64__ 1", "__x86_64 1", "__amd64__ 1", "__amd64 1", "__LP64__ 1", "_LP64 1",
    "__OpenBSD__ 1", "__unix__ 1", "__unix 1", "__ELF__ 1",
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

/* The floating formats of the targets, with the values GCC gives them. */
static const struct float_format ieee_single = {
    24, 6, -125, -37, 128, 38, 9,
    "3.40282346638528859811704183484516925e+38",
    "1.19209289550781250000000000000000000e-7",
    "1.17549435082228750796873653722224568e-38"
};

static const struct float_format ieee_double = {
    53, 15, -1021, -307, 1024, 308, 17,
    "1.79769313486231570814527423731704357e+308",
    "2.22044604925031308084726333618164062e-16",
    "2.22507385850720138309023271733240406e-308"
};

/* The x87's 80 bits, whose significand has no hidden bit: 64 bits for 64 digits */
static const struct float_format x87_extended = {
    64, 18, -16381, -4931, 16384, 4932, 21,
    "1.18973149535723176502126385303097021e+4932",
    "1.08420217248550443400745280086994171e-19",
    "3.36210314311209350626267781732175260e-4932"
};

static const struct float_format ieee_quad = {
    113, 33, -16381, -4931, 16384, 4932, 36,
    "1.18973149535723176508575932662800702e+4932",
    "1.92592994438723585305597794258492732e-34",
    "3.36210314311209350626267781732175260e-4932"
};

/*
 * The targets chk knows, as GCC lays out their types. The fields are in the
 * order of struct target: short, int, long, long long, pointer, float, double,
 * long double and va_list, each as { size, alignment, preferred alignment }
 * (see struct layout), then what a va_list is, and the alignment of a function; then whether char is
 * signed, size_t, ptrdiff_t and wchar_t, the floating formats of float, double
 * and long double, FLT_EVAL_METHOD, and whether the limits are written as
 * Clang writes them.
 */
static const struct target targets[] = {
    {
        "x86_64-linux",
        { 2, 2, 0 }, { 4, 4, 0 }, { 8, 8, 0 }, { 8, 8, 0 }, { 8, 8, 0 },
        { 4, 4, 0 }, { 8, 8, 0 }, { 16, 16, 0 }, { 24, 8, 0 }, VA_LIST_ARRAY, 1, 0,
        1, TY_ULONG, TY_LONG, TY_INT,
        &ieee_single, &ieee_double, &x87_extended, 0, 0,
        x86_64_linux_macros
    },
    {
        /*
         * laid out as x86_64-linux: OpenBSD's amd64 has the same ABI, and differs in its macros, which
         * are Clang's, OpenBSD's compiler, limits included
         */
        "x86_64-openbsd",
        { 2, 2, 0 }, { 4, 4, 0 }, { 8, 8, 0 }, { 8, 8, 0 }, { 8, 8, 0 },
        { 4, 4, 0 }, { 8, 8, 0 }, { 16, 16, 0 }, { 24, 8, 0 }, VA_LIST_ARRAY, 1, 0,
        1, TY_ULONG, TY_LONG, TY_INT,
        &ieee_single, &ieee_double, &x87_extended, 0, 1,
        x86_64_openbsd_macros
    },
    {
        /*
         * long long and double are aligned to 4 in a struct, though GCC prefers 8 for them, long
         * double is 12 bytes, and the x87 computes float and double as long double
         */
        "i386-linux",
        { 2, 2, 0 }, { 4, 4, 0 }, { 4, 4, 0 }, { 8, 4, 8 }, { 4, 4, 0 },
        { 4, 4, 0 }, { 8, 4, 8 }, { 12, 4, 0 }, { 4, 4, 0 }, VA_LIST_POINTER, 1, 0,
        1, TY_UINT, TY_INT, TY_LONG,
        &ieee_single, &ieee_double, &x87_extended, 2, 0,
        i386_linux_macros
    },
    {
        /* plain char is unsigned, and long double is IEEE's 128 bits, in software */
        "aarch64-linux",
        { 2, 2, 0 }, { 4, 4, 0 }, { 8, 8, 0 }, { 8, 8, 0 }, { 8, 8, 0 },
        { 4, 4, 0 }, { 8, 8, 0 }, { 16, 16, 0 }, { 32, 8, 0 }, VA_LIST_STRUCT, 4, 1,
        0, TY_ULONG, TY_LONG, TY_UINT,
        &ieee_single, &ieee_double, &ieee_quad, 0, 0,
        aarch64_linux_macros
    }
};

/*
 * The size in bytes of a basic type, or of a pointer, on the target: kind is
 * one before TY_ARRAY. A complex type is two of its real type.
 */
/* Has the target GCC's __int128, as every one whose long is 8 bytes has? */
int has_int128(const struct target *target)
{
    return target->longs.size == 8;
}

int basic_size(const struct target *target, enum type_kind kind)
{
    switch (kind) {
    case TY_VOID:
        return 0;   /* void has no size: the semantic phase reports sizeof (void) */
    case TY_BOOL:
    case TY_CHAR:
    case TY_SCHAR:
    case TY_UCHAR:
        return 1;
    case TY_SHORT:
    case TY_USHORT:
        return target->shorts.size;
    case TY_INT:
    case TY_UINT:
        return target->ints.size;
    case TY_LONG:
    case TY_ULONG:
        return target->longs.size;
    case TY_LLONG:
    case TY_ULLONG:
        return target->long_longs.size;
    case TY_INT128:
    case TY_UINT128:
        return 16;
    case TY_FLOAT:
    case TY_FLOAT32:
        return target->floats.size;
    case TY_DOUBLE:
    case TY_FLOAT64:
    case TY_FLOAT32X:
        return target->doubles.size;
    case TY_LDOUBLE:
    case TY_FLOAT64X:
        return target->long_doubles.size;
    case TY_FLOAT128:
        return 16;
    case TY_CFLOAT:
        return 2 * target->floats.size;
    case TY_CDOUBLE:
        return 2 * target->doubles.size;
    case TY_CLDOUBLE:
        return 2 * target->long_doubles.size;
    case TY_VA_LIST:
        return target->va_lists.size;
    case TY_PTR:
        return target->pointers.size;
    default:
        return 0;   /* an array, a function or a tag: not basic */
    }
}

/* The alignment l gives: its preferred one, if asked for and it has one. See struct layout. */
static int align_of(const struct layout *l, int preferred)
{
    return preferred && l->prefer != 0 ? l->prefer : l->align;
}

/*
 * The alignment in bytes of a basic type, or of a pointer, on the target, as
 * basic_size takes kind: the one a struct's member gets, or with preferred,
 * GCC's preferred one, which its __alignof__ gives. A complex type is aligned
 * as its real type is.
 */
int basic_align(const struct target *target, enum type_kind kind, int preferred)
{
    switch (kind) {
    case TY_BOOL:
    case TY_CHAR:
    case TY_SCHAR:
    case TY_UCHAR:
        return 1;
    case TY_SHORT:
    case TY_USHORT:
        return align_of(&target->shorts, preferred);
    case TY_INT:
    case TY_UINT:
        return align_of(&target->ints, preferred);
    case TY_LONG:
    case TY_ULONG:
        return align_of(&target->longs, preferred);
    case TY_LLONG:
    case TY_ULLONG:
        return align_of(&target->long_longs, preferred);
    case TY_INT128:
    case TY_UINT128:
    case TY_FLOAT128:
        return 16;
    case TY_FLOAT:
    case TY_FLOAT32:
    case TY_CFLOAT:
        return align_of(&target->floats, preferred);
    case TY_DOUBLE:
    case TY_FLOAT64:
    case TY_FLOAT32X:
    case TY_CDOUBLE:
        return align_of(&target->doubles, preferred);
    case TY_LDOUBLE:
    case TY_FLOAT64X:
    case TY_CLDOUBLE:
        return align_of(&target->long_doubles, preferred);
    case TY_VA_LIST:
        return align_of(&target->va_lists, preferred);
    case TY_PTR:
        return align_of(&target->pointers, preferred);
    default:
        return 0;   /* void, an array, a function or a tag: not basic */
    }
}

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
#elif defined(__x86_64__) && defined(__OpenBSD__)
    return find_target("x86_64-openbsd");
#elif defined(__i386__) && defined(__linux__)
    return find_target("i386-linux");
#elif defined(__aarch64__) && defined(__linux__)
    return find_target("aarch64-linux");
#else
    return NULL;
#endif
}
