/* expect: lvalue required as left operand of assignment */
int (*fp)(void);
void g(void) { *fp = 0; }       /* *fp designates a function, which is no object */
