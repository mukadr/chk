/* expect: sizeof can't be applied to a bit-field */
struct B { int w : 3; } b;
unsigned long n = sizeof b.w;
