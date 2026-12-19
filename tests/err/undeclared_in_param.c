/* expect: 'n' undeclared */
void f(int a[n], int n);    /* n is declared after the array that uses it */
