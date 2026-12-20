/* options: -std=gnu11 */
/* expect: 'goto *' needs a pointer */
/* A computed goto jumps where a pointer points. */
void f(int i) { goto *i; }
