/* options: -std=gnu11 */
/* expect: expected '(', found 'x' */
/* An operand's expression is in parentheses. */
void f(void) { int x; asm("" : "=r" x); }
