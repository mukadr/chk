/* expect: a cast needs a scalar operand: a number or a pointer */
struct T { int x; } t;
void g(void) { (int) t; }
