/* #else keeps its lines if the group before it was skipped, and skips them if it was kept. */
#define YES
#ifdef YES
int a = 1;
#else
int a = 2;
#endif
#ifdef NO
int b = 1;
#else
int b = 2;
#endif
#ifndef YES
int c = 1;
#else
int c = 2;
#endif
#ifdef NO
#ifdef YES
int d = 1;
#else                   /* belongs to the inner #ifdef, so it doesn't end the skipped group */
int d = 2;
#endif
#else
int d = 3;
#endif
#ifdef YES
#ifdef NO
int e = 1;
#else
int e = 2;
#endif
#else                   /* the outer #ifdef's: the inner one is closed */
#ifdef YES
int e = 3;
#else
int e = 4;
#endif
#endif
int f;
#ifdef NO
#else                   /* both groups may be empty */
#endif
int g;
