/* '&&', '||' and '?:' in #if: each group here is kept, unless its comment says otherwise. */
#if (0 && 0) + (0 && 2) + (2 && 0) + (2 && 2) == 1  /* the result is 0 or 1 */
int a1;
#endif
#if (0 || 0) + (0 || 2) + (2 || 0) + (2 || 2) == 3
int a2;
#endif
#if 0 && 1 / 0                                      /* not kept, but the 1 / 0 is not evaluated, so not an error */
int a3;
#endif
#if 1 || 1 / 0
int a4;
#endif
#if 0 && 1 / 0 && 1 / 0 || 1                        /* still decided at the second '&&' */
int a5;
#endif
#if 0 && (1 || 1 / 0 || 1 % 0) || 1                 /* unevaluated inside unevaluated */
int a6;
#endif
#if 1 || 0 && 0                                     /* '&&' before '||' */
int a7;
#endif
#if 0 && 0 | 1                                      /* '|' before '&&': not kept */
int a8;
#endif
#if (1 ? 2 : 1 / 0) == 2
int a9;
#endif
#if (0 ? 1 / 0 : 3) == 3
int a10;
#endif
#if (1 ? 1 : 0 ? 2 : 3) == 1                        /* right associative: 1 ? 1 : (0 ? 2 : 3) */
int a11;
#endif
#if (1 ? 0 ? 4 : 5 : 6) == 5                        /* the first ':' belongs to the second '?' */
int a12;
#endif
#if 1 || 0 ? 0 : 1                                  /* '||' before '?': not kept */
int a13;
#endif
#if VERSION && 100 / VERSION > 5                    /* what it is for: VERSION is no macro, so not kept */
int a14;
#endif
