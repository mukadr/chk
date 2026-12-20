/* expect: expected type, found '__attribute__' */
/* C has no __attribute__: it is GNU C's. */
__attribute__((unused)) int x;
