/* options: -std=gnu11 */
/* expect: expected ':', before the labels of 'asm goto', found ')' */
/* Even with no other section. */
void f(void) { asm goto (""); out: ; }
