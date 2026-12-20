/* options: -std=gnu11 */
/* expect: expected ';' or a declaration after attributes, found 'x' */
/* A name that is no type isn't one: GCC would take it for a declaration with no type. */
void f(int x) { __attribute__((unused)) x = 1; }
