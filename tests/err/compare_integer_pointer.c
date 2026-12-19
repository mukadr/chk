/* expect: '!=' compares a pointer with an integer that is no null pointer constant */
int *p;
int f(void) { return 1 != p; }
