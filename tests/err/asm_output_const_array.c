/* options: -std=gnu11 */
/* expect: an output operand of 'asm' can't be const */
/* An array may be an output, but not one of const elements. */
const int t[2] = { 1, 2 };
void f(void) { asm("" : "=m"(t)); }
