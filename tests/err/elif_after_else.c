/* expect: '#elif' after '#else' */
/* the #else's group is kept, and the #elif is seen there */
#if 0
#else
#elif 1
#endif
