/* options: -std=gnu11 */
/* expect: the initialization of 'r' drops the 'const' of what the pointer points to */
/* ?: points to an array with the qualifiers of both, so a const one: GCC warns. */
char names[4][32];
const char fixed[4][32];
int c;
void f(void) { char (*r)[32] = c ? names : fixed; }
