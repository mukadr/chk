/* options: -std=gnu11 */
/* expect: an index designator must be a constant */
/* Each end is an integer constant. */
int n;
void f(void) { int a[4] = { [0 ... n] = 0 }; }
