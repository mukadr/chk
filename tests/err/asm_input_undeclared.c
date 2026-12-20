/* options: -std=gnu11 */
/* expect: 'u' undeclared */
/* An operand's expression is checked as any other. */
void f(void) { asm("" : : "r"(u)); }
