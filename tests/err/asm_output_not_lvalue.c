/* options: -std=gnu11 */
/* expect: an output operand of 'asm' must be an lvalue */
/* asm writes its outputs, so each is an lvalue. */
void f(int x) { asm("" : "=r"(x + 1)); }
