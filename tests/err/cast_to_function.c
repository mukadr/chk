/* expect: a cast must be to void or to a scalar type: a number or a pointer */
int f(void);
void g(void) { (int (void)) f; }
