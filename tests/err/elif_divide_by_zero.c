/* expect: division by zero in '#elif' */
/* no group was kept before it, so the #elif is evaluated */
#if 0
#elif 1 / 0
#endif
