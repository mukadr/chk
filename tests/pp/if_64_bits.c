/* #if computes in intmax_t and uintmax_t (C99 6.10.1p3), 64 bits on every target, even where chk is built for a machine whose long has 32: each line below must come out as a 1. */
#if 0x7fffffffffffffff > 0x7fffffff     /* both fit, and the first is the larger */
1
#endif
#if 1 << 40 == 0x10000000000            /* no bit shifted out at 32 */
1
#endif
#if 4294967296 * 2147483647 / 4294967296 == 2147483647     /* a product past 32 bits, still a long long */
1
#endif
#if -1 < 0 && 0xffffffff > 0            /* 0xffffffff fits a long long, so it stays signed: no conversion */
1
#endif
#if 0xffffffffffffffff == -1            /* too large for long long: unsigned, and -1 converts to it */
1
#endif
#if 9223372036854775807 + 0 > 0         /* the largest long long */
1
#endif
#if -9223372036854775807 - 1 < 0        /* the smallest */
1
#endif
#if (-9223372036854775807 - 1) / -1 < 0 /* overflows; chk wraps it around, as GCC does */
1
#endif
#if -1 >> 40 == -1                      /* the sign shifted in, all 64 bits of it */
1
#endif
