/* expect: a cast needs a scalar operand: a number or a pointer */
void v(void);
void g(void) { (int) v(); }         /* void has no value to cast */
