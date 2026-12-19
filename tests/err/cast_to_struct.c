/* expect: a cast must be to void or to a scalar type: a number or a pointer */
struct T { int x; } t;
void g(void) { (struct T) t; }      /* not even to its own type */
