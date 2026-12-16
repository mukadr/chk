/* expect: a second '#else' for the same '#if' */
/* the first #else is kept, so the second is found while reading its group */
#ifdef A
#else
int x;
#else
#endif
