/* options: -std=gnu11 */
/* expect: 'const' is not a qualifier of 'asm' */
/* asm takes volatile and inline, not the other type qualifiers. */
void f(void) { asm const(""); }
