/* options: -std=gnu11 */
/* expect: 'asm' is '__volatile__' twice */
/* Each qualifier of asm may be given once. */
void f(void) { asm volatile __volatile__(""); }
