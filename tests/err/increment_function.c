/* expect: lvalue required as increment operand */
int f(void);
void g(void) { f++; }           /* & may take a function, but ++ can't change one */
