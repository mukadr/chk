/* options: -std=gnu11 */
/* expect: an output operand of 'asm' can't be const */
/* A const object can't be written, by asm either. */
const int c = 1;
void f(void) { asm("" : "=r"(c)); }
