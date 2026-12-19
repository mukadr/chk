/* expect: lvalue required as decrement operand */
enum { RED };
void g(void) { --RED; }
