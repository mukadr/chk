/* options: -std=gnu11 */
/* expect: label 'out' is not defined in this function */
/* Only the function's own labels: g's out is not f's. */
void f(void) { void *p = &&out; }
void g(void) { out: ; }
