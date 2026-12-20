/* expect: 'x' can't be declared 'extern': a parameter takes only register */
void f(int n, extern int x);
