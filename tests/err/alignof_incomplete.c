/* expect: _Alignof can't be applied to an incomplete type */
/* A struct with no body yet has no alignment. */
struct S;
int a = _Alignof(struct S);
