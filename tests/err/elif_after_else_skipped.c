/* expect: '#elif' after '#else' */
/* the #else's group is skipped, but the #elif is still recognized */
#if 1
#else
#elif 1
#endif
