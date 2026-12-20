/* options: -std=gnu11 */
/* expect: a cast must be to void or to a scalar type: a number or a pointer */
/* Only to its own type: two structs alike are still two types. */
struct S { int a; } s;
struct T { int a; } t;
void f(void) { t = (struct T) s; }
