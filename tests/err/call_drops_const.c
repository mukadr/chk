/* expect: argument 1 of 'takes' drops the 'const' of what the pointer points to */
void takes(int *p);
const int *cp;
void f(void) { takes(cp); }
