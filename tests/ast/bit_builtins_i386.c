/* options: -std=gnu11 --target=i386-linux */
/* On i386 a long is 32 bits, so clzl counts in 32, and a 64-bit bswap's result is an unsigned long long. */
enum { CLZL = __builtin_clzl(1), POPCOUNTL = __builtin_popcountl(-1) };   /* 31, 32 */
_Static_assert(__builtin_bswap64(1) == 1ULL << 56, "");
