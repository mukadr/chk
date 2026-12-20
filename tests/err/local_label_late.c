/* options: -std=gnu11 */
/* expect: expected expression, found '__label__' */
/* Local labels come first in a block. */
void f(void) { int x; __label__ out; out: ; }
