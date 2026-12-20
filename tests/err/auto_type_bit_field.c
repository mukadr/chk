/* options: -std=gnu11 */
/* expect: '__auto_type' can't be applied to a bit-field */
/* A bit-field's width is no part of a type, so it has none to give. */
struct S { int b : 3; } s;
void f(void) { __auto_type x = s.b; }
