/* expect: argument 1 of 'takes' drops the 'const' of what the pointer points to */
void takes(char s[]);           /* a pointer to char, once adjusted */
const char *cs;
void f(void) { takes(cs); }
