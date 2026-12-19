/* expect: 'W' undeclared */
void f(struct S { int x : W; } *p);             /* the body is the parameter's */
