/* options: -std=gnu11 */
/* expect: label 'out' is defined twice in the block that declares it: the first is on line 4 */
/* Its block defines it once, nested blocks included. */
void f(void) { __label__ out; out: ; { out: ; } }
