/* expect: _Alignof can't be applied to a function */
/* A function type has no alignment in C. */
int a = _Alignof(int (void));
