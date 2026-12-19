/* expect: a bit-field's width must be an integer constant expression */
int n;
struct S { int a : n; };
