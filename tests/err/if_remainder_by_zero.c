/* expect: division by zero in '#if' */
/* NAME is no macro, so it is 0 */
#if 1 % NAME
#endif
