/* expect: '&' can't take the address of bit-field 'b' */
struct T { int b : 3; } *tp;
void g(void) { (void) &(tp->b); }   /* through a pointer too, and in parentheses */
