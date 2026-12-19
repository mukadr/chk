/* expect: a bit-field's width can't be negative, as -1 is */
struct S { int a : -1; };
