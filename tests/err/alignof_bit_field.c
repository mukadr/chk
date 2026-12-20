/* options: -std=gnu11 */
/* expect: _Alignof can't be applied to a bit-field */
/* A bit-field has no alignment of its own, as it has no size. */
struct S { int b : 3; } s;
int a = __alignof__(s.b);
