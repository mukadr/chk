/* options: -std=gnu11 */
/* expect: 'goto *' needs a pointer */
/* An array is no pointer, before it would be converted to one, as GCC has it. */
void f(void) { goto *"abc"; }
