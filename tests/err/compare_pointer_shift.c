/* expect: '==' compares a pointer with an integer that is no null pointer constant */
int *p;
int f(void) { return p == (1 << 40) * 0; }  /* nor a shift by more than an int has */
