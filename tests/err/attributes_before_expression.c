/* options: -std=gnu11 */
/* expect: expected ';' or a declaration after attributes, found '++' */
/* After attributes, GCC takes ; or a declaration, not an expression. */
void f(int x) { __attribute__((unused)) ++x; }
