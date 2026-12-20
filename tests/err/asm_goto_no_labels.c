/* options: -std=gnu11 */
/* expect: expected ':', before the labels of 'asm goto', found ')' */
/* asm goto must list where it may jump. */
void f(void) { asm goto ("" :::); out: ; }
