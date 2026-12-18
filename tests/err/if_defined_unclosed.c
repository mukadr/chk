/* expect: expected ')' after 'defined(ONE' */
#define ONE 1
#if defined(ONE
#endif
