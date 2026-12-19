/* expect: a bit-field's width must be an integer constant expression */
struct S { int a : (1, 2); };
