/* expect: _Alignof can't be applied to an incomplete type */
/* Nor an array of unknown size. */
int a = _Alignof(int []);
