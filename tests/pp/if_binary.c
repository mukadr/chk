/* The binary operators of #if: each group here is kept, unless its comment says otherwise. */
#if 7 * 3 == 21 & 7 / 2 == 3 & 7 % 4 == 3
int a1;
#endif
#if 7 + 3 == 10 & 7 - 3 == 4
int a2;
#endif
#if 1 << 4 == 16 & 16 >> 3 == 2
int a3;
#endif
#if (2 < 3) + (3 > 2) + (2 <= 2) + (2 >= 2) == 4
int a4;
#endif
#if (2 < 2) + (2 > 2) + (3 <= 2) + (2 >= 3) == 0
int a5;
#endif
#if (6 & 3) == 2 & (6 ^ 3) == 5 & (6 | 3) == 7 & 6 != 3
int a6;
#endif
#if 10 - 4 - 3 == 3                             /* left associative: (10 - 4) - 3 */
int a7;
#endif
#if 100 / 10 / 5 == 2
int a8;
#endif
#if 1 << 2 << 3 == 32
int a9;
#endif
#if 3 > 2 > 1                                   /* (3 > 2) > 1 is 1 > 1: not kept */
int a10;
#endif
#if -2 * 3 == -6                                /* each level binds tighter than the next: unary before '*' */
int a11;
#endif
#if 2 + 3 * 4 == 14                             /* '*' before '+' */
int a12;
#endif
#if 1 << 2 + 1 == 8                             /* '+' before '<<' */
int a13;
#endif
#if 1 < 1 << 1                                  /* '<<' before '<' */
int a14;
#endif
#if 2 == 1 < 2                                  /* '<' before '==': 2 == (1 < 2), not kept */
int a15;
#endif
#if 2 & 2 == 2                                  /* '==' before '&': 2 & 1, not kept */
int a16;
#endif
#if 1 ^ 1 & 0                                   /* '&' before '^' */
int a17;
#endif
#if 1 | 1 ^ 1                                   /* '^' before '|' */
int a18;
#endif
#if (1 | 1) ^ 1                                 /* parentheses change it: not kept */
int a19;
#endif
#if -1 < 0                                      /* values are signed */
int a20;
#endif
#if -7 / 2 == -3 & -7 % 2 == -1
int a21;
#endif
#if -8 >> 1 == -4
int a22;
#endif
#if (-0x7fffffffffffffff - 1) / -1 < 0          /* overflow wraps around */
int a23;
#endif
#if (-0x7fffffffffffffff - 1) % -1 == 0
int a24;
#endif
#if 1 << 1000 == 0 & -1 >> 1000 == -1           /* every bit is shifted out */
int shifted;
#endif
#define VERSION(major, minor) ((major) * 100 + (minor))
#define CURRENT VERSION(3, 14)
#if CURRENT >= VERSION(3, 2)
int new_enough;
#endif
