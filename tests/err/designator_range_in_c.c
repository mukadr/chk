/* expect: expected ']', found '...' */
/* A range is GNU C's. */
int a[4] = { [0 ... 3] = 0 };
