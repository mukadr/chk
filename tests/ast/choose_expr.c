/* options: -std=gnu11 */
/* GNU C's __builtin_choose_expr is its second operand if its first, a constant, isn't 0, else its third: unconverted, so it has that one's type, and is an lvalue or a constant if that one is. */
#define __is_constexpr(x) (sizeof (int) == sizeof (*(8 ? ((void *) ((long) (x) * 0l)) : (int *) 8)))
struct P { int x; } sp;
int i;
double d;
static int t = __builtin_choose_expr(1, 3, 4);          /* a constant initializer */
static int *q = __builtin_choose_expr(0, 5, &t);        /* an address constant */
enum { E = __builtin_choose_expr(2 > 1, 7, 8) };        /* 7 */
enum { K = __builtin_choose_expr(__is_constexpr(3), 1, 2) };    /* the kernel's test: 1 */
struct S { int y; };
enum { W = __builtin_choose_expr(sizeof (struct S) == 4, 1, 2) };   /* known once struct S is laid out */
void f(int n)
{
    __builtin_choose_expr(1, i, d) = 3;                 /* int, an lvalue */
    __builtin_choose_expr(0, i, sp).x = 3;              /* struct P */
    __builtin_choose_expr(0, i, d);                     /* double: not the usual arithmetic conversions */
    __builtin_choose_expr(__is_constexpr(n), 1, 2.0);   /* n is no constant: double */
    (void) __builtin_choose_expr(1, 1, sp);             /* the one not chosen may be of any type */
}
