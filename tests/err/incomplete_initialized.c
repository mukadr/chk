/* expect: 's' has incomplete type 'struct S' */
struct S s = { 1 };             /* an initializer makes it a definition now, not a tentative one */
struct S { int x; };
