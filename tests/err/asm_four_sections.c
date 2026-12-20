/* options: -std=gnu11 */
/* expect: expected ')', found ':' */
/* Outputs, inputs and what it changes: a fourth section is only for asm goto's labels. */
void f(void) { int x; asm("" : "=r"(x) : : : ); }
