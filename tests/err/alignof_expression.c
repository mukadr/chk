/* expect: expected type name, found 'g' */
/* C11's _Alignof takes a type name only, unlike sizeof: an expression is GNU C's. */
int g;
int a = _Alignof(g);
