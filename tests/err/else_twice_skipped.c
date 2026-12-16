/* expect: a second '#else' for the same '#if' */
/* the first #else is skipped, so the second is found while skipping */
#ifndef A
#else
int x;
#else
#endif
