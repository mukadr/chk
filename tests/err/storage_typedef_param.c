/* expect: 'x' can't be declared 'typedef': a parameter takes only register */
void f(typedef int x);                  /* typedef is a storage class */
