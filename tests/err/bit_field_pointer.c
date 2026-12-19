/* expect: a bit-field must have an integer type */
struct S { int *p : 2; };
