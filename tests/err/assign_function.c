/* expect: lvalue required as left operand of assignment */
int f(void);
void g(void) { f = 0; }
