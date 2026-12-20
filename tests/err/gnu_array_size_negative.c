/* options: -std=gnu11 */
/* expect: an array size can't be negative, as -1 is */
/* A negative size is still an error. */
int b[-1];
