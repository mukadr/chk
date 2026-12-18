/* The macros C predefines with a fixed value: chk is a hosted C99 implementation. */
int stdc = __STDC__;
int hosted = __STDC_HOSTED__;
long version = __STDC_VERSION__;
#if __STDC_VERSION__ >= 199901L         /* how a program asks for C99 */
int c99;
#endif
#ifdef __STDC_HOSTED__                  /* they are macros like any other */
int has_library;
#endif
#define STDC_PLUS_ONE __STDC__ + 1      /* and are expanded in a macro's body */
int two = STDC_PLUS_ONE;
