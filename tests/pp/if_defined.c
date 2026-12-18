/* defined X is 1 if X is a macro's name, and 0 if not. */
#define ONE 1
#define EMPTY
#define F(x) x
#if defined ONE
int a;
#endif
#if defined(ONE)        /* the parentheses are optional */
int b;
#endif
#if defined ( ONE )
int c;
#endif
#if defined TWO         /* no such macro */
int no_d;
#endif
#if !defined TWO
int e;
#endif
#if defined EMPTY       /* a macro that expands to nothing is still defined */
int f;
#endif
#if defined F           /* so is a function-like macro, with no call */
int g;
#endif
#if defined ONE && defined(F) && !defined(TWO)
int h;
#endif
#define ZERO 0
#if defined ZERO        /* the name isn't expanded: its value doesn't matter */
int i;
#endif
#define defined_late 1
#undef defined_late
#if defined defined_late        /* #undef took it away */
int no_j;
#endif
#if defined int         /* a keyword is a name too, and no macro */
int no_k;
#endif
#if 0
#if defined             /* not looked at in a skipped group */
#endif
#endif
int l;
