/* expect: lvalue required as unary '&' operand */
enum { RED };
int *p = &RED;
