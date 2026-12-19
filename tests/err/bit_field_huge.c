/* expect: a bit-field's width, 2147483648, is more than the 32 bits of 'int' */
struct S { int a : 2147483648; };
