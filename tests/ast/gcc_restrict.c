/* GCC's __restrict is restrict. OpenBSD's <stdio.h> declares getdelim this way, and its <sys/cdefs.h>
   defines no macro to take __restrict away, so it must not be read as a parameter's name. */
typedef struct FILE FILE;
long getdelim(char ** __restrict, unsigned long * __restrict, int, FILE * __restrict);
int printf(const char * __restrict, ...);
