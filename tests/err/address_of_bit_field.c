/* expect: '&' can't take the address of bit-field 'b' */
struct T { int b : 3; } t;
int *p = &t.b;                  /* a bit-field may start inside a byte */
