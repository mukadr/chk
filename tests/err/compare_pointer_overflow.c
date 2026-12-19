/* expect: '==' compares a pointer with an integer that is no null pointer constant */
int *p;
int f(void) { return p == (2147483647 + 1) * 0; }   /* nor does an overflow */
