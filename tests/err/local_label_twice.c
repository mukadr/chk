/* options: -std=gnu11 */
/* expect: label 'out' is declared twice with __label__ in one block */
/* A block declares a local label once. */
void f(void) { __label__ out, out; out: ; }
