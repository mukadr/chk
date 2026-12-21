/* options: -std=gnu11 --target=i386-linux */
/* On i386 a pointer is 32 bits: a cast to a narrower or as wide an integer keeps its bits, and one to a wider integer sign-extends them, as GCC has it. */
_Static_assert((unsigned long)(void *)-1 == 0xffffffffUL, "as wide as a pointer");
_Static_assert((unsigned long long)(void *)-1 == ~0ULL, "sign-extended");
_Static_assert((unsigned long long)(void *)0x7fffffff == 0x7fffffffULL, "a positive address");
