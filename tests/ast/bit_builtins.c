/* options: -std=gnu11 */
/* GNU C's built-ins on the bits of an integer are folded as GCC folds them when their argument is a constant: it is converted to the parameter's type first, and clz and ctz of 0 are the width, as GCC 16 has it. The kernel's ilog2 sizes a struct's array with clzll. */
enum {
    CLZ = __builtin_clz(1),                 /* 31 */
    CLZ0 = __builtin_clz(0),                /* 32 */
    CLZ_CUT = __builtin_clz(1ULL << 33),    /* the argument is an unsigned int, 0: 32 */
    CLZLL = __builtin_clzll(1),             /* 63 */
    CLZL = __builtin_clzl(1),               /* 63 on x86_64 */
    CTZ = __builtin_ctzll(1ULL << 40),      /* 40 */
    CTZ0 = __builtin_ctz(0),                /* 32 */
    FFS = __builtin_ffs(-8),                /* 4 */
    FFS0 = __builtin_ffs(0),                /* 0 */
    FFSLL = __builtin_ffsll(1LL << 40),     /* 41 */
    POPCOUNT = __builtin_popcountll(-1),    /* 64 */
    PARITY = __builtin_parity(7),           /* 1 */
    BSWAP16 = __builtin_bswap16(0x1234),    /* 0x3412 */
    BSWAP32 = __builtin_bswap32(0x12345678) /* 0x78563412 */
};
unsigned __ilog2_u32(unsigned);
#define ilog2(n) (__builtin_constant_p(n) ? ((n) < 2 ? 0 : 63 - __builtin_clzll(n)) : __ilog2_u32(n))
struct mutex { int locked; };
struct kernfs_global_locks {
    struct mutex node_mutex[1 << (2 * ilog2(32))];  /* 1 << 10 */
};
