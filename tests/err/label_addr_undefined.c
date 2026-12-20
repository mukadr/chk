/* options: -std=gnu11 */
/* expect: label 'nowhere' is not defined in this function */
/* A label's address needs the label, as a goto does. */
void f(void) { void *p = &&nowhere; }
