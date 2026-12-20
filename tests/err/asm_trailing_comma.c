/* options: -std=gnu11 */
/* expect: expected a string literal, the constraint of an 'asm' operand, found ')' */
/* A section of operands may be empty, but not end in a comma. */
void f(void) { int x; asm("" : "=r"(x),); }
