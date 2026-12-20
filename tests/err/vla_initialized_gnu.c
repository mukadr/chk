/* options: -std=gnu11 */
/* expect: 'v' is a variable length array, which can't be initialized */
/* In GNU C too, a list with items has nothing to be checked against. */
void f(int n) { int v[n] = { 1 }; }
