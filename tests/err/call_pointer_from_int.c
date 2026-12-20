/* expect: argument 2 of 'takes' makes a pointer from an integer that is no null pointer constant */
void takes(int n, int *p);
void f(void) { takes(1, 2); }
