/* expect: division by zero in a constant expression */
struct S { int a : 1 / 0; };
