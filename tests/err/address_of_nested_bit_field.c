/* expect: '&' can't take the address of bit-field 'c' */
struct T { struct { int c : 2; } in; } t;
void g(void) { (void) &t.in.c; }
