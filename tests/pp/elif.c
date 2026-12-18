/* #elif keeps its group if no group before it was kept and its expression isn't 0. */
#if 0
int no_a;
#elif 1
int a;
#endif
#if 0
int no_b;
#elif 0
int no_b;
#elif 2                 /* the first one that isn't 0 wins */
int b;
#elif 3                 /* not this one too */
int no_b;
#else
int no_b;
#endif
#if 1
int c;
#elif 1 / 0             /* a group was kept, so this is not evaluated */
#elif +                 /* not even parsed */
#else
int no_c;
#endif
#if 0
int no_d;
#elif 0
int no_d;
#else                   /* no group was kept, so the #else's is */
int d;
#endif
#define TWO 2
#if TWO == 1
int no_e;
#elif defined TWO && TWO == 2   /* defined and macros, as in #if */
int e;
#endif
#ifdef THREE            /* #elif follows #ifdef and #ifndef too */
int no_f;
#elif TWO
int f;
#endif
#if 0
#if 1                   /* a skipped group: its #elif belongs to the inner #if */
#elif 1
int no_g;
#endif
int no_g;
#elif 1
int g;
#endif
#if 0
#elif 1
#if 0                   /* nested inside a kept #elif group */
int no_h;
#elif 1
int h;
#endif
#endif
