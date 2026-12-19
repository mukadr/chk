/* expect: lvalue required as left operand of assignment */
enum { RED };
void g(void) { RED = 1; }       /* an enumerator is a value, though its node is a name */
