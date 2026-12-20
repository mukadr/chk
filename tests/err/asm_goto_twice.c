/* options: -std=gnu11 */
/* expect: 'asm goto' lists the label 'out' twice */
/* A label is listed once. */
void f(void) { asm goto ("" :::: out, out); out: ; }
