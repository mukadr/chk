/* Unsigned values in #if: each group here is kept, unless its comment says otherwise. */
#if -1 > 0u                                         /* -1 becomes the largest unsigned value */
int a1;
#endif
#if -1 > 0                                          /* but signed, it is not larger: not kept */
int a2;
#endif
#if -1 > 0LU                                        /* any suffix with a u in it */
int a3;
#endif
#if -1 > 0L                                         /* but not L: not kept */
int a4;
#endif
#if -1 > 0xffffffffffffffff - 1                     /* too large for a long, so unsigned without a suffix */
int a5;
#endif
#if 0u - 1 > 0                                      /* the result of an operator is unsigned if either operand is */
int a6;
#endif
#if -1 / 2u > 0
int a7;
#endif
#if -1 % 10u == 5                                   /* 18446744073709551615 % 10, not -1 */
int a8;
#endif
#if -1 * 1u > 0
int a9;
#endif
#if (-1 | 0u) > 0 && (-1 & ~0u) > 0 && (-1 ^ 0u) > 0
int a10;
#endif
#if -1u > 0 && ~0u > 0                              /* the unary operators keep the type */
int a11;
#endif
#if !0u - 2 < 0                                     /* but ! gives a signed 1 */
int a12;
#endif
#if (0u == 0) - 2 < 0 && (0u < 1) - 2 < 0           /* and so do the comparisons */
int a13;
#endif
#if (1u && 1u) - 2 < 0 && (1u || 1u) - 2 < 0        /* and the logical operators */
int a14;
#endif
#if -8 >> 1u < 0                                    /* a shift has the type of its left side only */
int a15;
#endif
#if -8 + 0u >> 1 > 0                                /* an unsigned value shifts in zeros */
int a16;
#endif
#if (1 ? -1 : 0u) > 0                               /* both operands give ?: its type, chosen or not */
int a17;
#endif
#if (1 ? -1 : 1u / 0) > 0                           /* even one that can't be evaluated */
int a18;
#endif
