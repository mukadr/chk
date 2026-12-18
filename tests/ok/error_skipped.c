/* #error only stops chk in a group that is kept. */
#define LINUX 1
#if defined LINUX
int linux;
#elif defined WINDOWS
#error not reached: a group was kept
#else
#error not reached either
#endif
#if 0
#error don't            /* a skipped group needn't even be tokens */
#endif
int x;
