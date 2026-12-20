/* expect: lvalue required as unary '&' operand */
extern void ev;                         /* declared, but no void expression is an lvalue */
void *p = &ev;
