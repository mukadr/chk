/* options: -std=gnu11 */
/* expect: lvalue required as unary '&' operand */
/* Only an object's name: an enumerator is a value, in GNU C too. */
enum { E };
int *p = &E;
