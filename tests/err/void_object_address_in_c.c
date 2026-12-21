/* expect: lvalue required as unary '&' operand */
/* In C a void expression is no lvalue, so & can't take an object of type void. */
extern const void start;
const void *p = &start;
