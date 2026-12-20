/* options: -std=gnu11 */
/* expect: 'asm' is 'goto' twice */
/* A qualifier comes once. */
void f(void) { asm goto goto ("" :::: out); out: ; }
