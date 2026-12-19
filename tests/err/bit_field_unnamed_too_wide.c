/* expect: a bit-field's width, 33, is more than the 32 bits of 'int' */
struct S { int a; int : 33; };
