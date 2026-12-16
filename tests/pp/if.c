/* #if keeps its lines if the expression isn't 0. */
#if 1
int a;
#endif
#if 0
int b = 1;
#else
int b = 2;
#endif
#if 0x0UL               /* 0 in hex, with a suffix */
int c;
#endif
#if !0
int d;
#endif
#if -1                  /* anything but 0 will do */
int e;
#endif
#if ~0
int f;
#endif
#if !~-1                /* -1 is all ones, so ~-1 is 0 */
int g;
#endif
#if - - !(+(2))
int h;
#endif
#if NAME                /* a name that is no macro counts as 0 */
int i;
#endif
#if !int                /* and so does a keyword */
int j;
#endif
#define ONE 1
#define NOT(x) !x
#define NAME NOT(ONE)
#if NAME                /* macros are expanded first: !1 */
int k;
#endif
#if NOT(NAME)
int l;
#endif
#if NOT                 /* a function-like macro's name with no '(' is just a name */
int m;
#endif
#if 0
#if 1 +                 /* not evaluated in a skipped group, so not an error */
#endif
#endif
int n = NOT(
#if ONE                 /* in the middle of a call */
    3
#endif
    );
