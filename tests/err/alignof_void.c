/* expect: _Alignof can't be applied to an incomplete type */
/* void is incomplete, and can't be completed. */
int a = _Alignof(void);
