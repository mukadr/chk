/* options: -std=gnu11 */
/* expect: expected a string literal, the template of 'asm', found '1' */
/* The template is a string literal, as written: not an expression. */
void f(void) { asm(1); }
