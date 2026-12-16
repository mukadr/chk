/* expect: division by zero in '#if' */
#if 1 ? 1 / 0 : 2
#endif
