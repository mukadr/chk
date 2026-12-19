/* expect: bit-field 'a' has a width of zero, which only one with no name may have */
struct S { int a : 0 && 1 / 0; int b : 1; };
