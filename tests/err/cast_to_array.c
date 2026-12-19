/* expect: a cast must be to void or to a scalar type: a number or a pointer */
int *p;
void g(void) { (int [3]) p; }
