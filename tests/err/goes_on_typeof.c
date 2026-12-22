/* options: -std=gnu11 */
/* expect: 'missing' undeclared */
/* expect: typeof can't be applied to a bit-field */
/* expect: unary '*' needs a pointer operand */
/* expect: an array size can't be negative, as -1 is */
/* a type made of an expression with an error is unknown, and the expression is checked once, however many copies
   of the type there are */
struct S { int bits : 3; } s;
typedef __typeof__(missing) T;
const T a, *b;
int use = sizeof(T) + a->m + *b(1);
const __typeof__(s.bits) c, d;
const __typeof__(*(s.bits + 1)) e, *f;
int *pointer = f;
typedef int Negative[-1];
const Negative g, h;
