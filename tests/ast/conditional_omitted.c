/* options: -std=gnu11 */
/* GNU C's a ?: b, whose middle operand is left out: a if it isn't 0, else b, with a evaluated once. Its type is a ? a : b's. */
int g(void);
int *p, *q;
long l;
int a = 3 ?: 4;                         /* a constant: 3 */
int b = 0 ?: 4;                         /* and 4 */
char c[2 ?: 1];                         /* a constant expression, as ?: is */
void f(int x)
{
    int *r = p ?: q;                    /* the condition is the value: a pointer here */
    long m = x ?: l;                    /* of the operands' common type */
    int n = g() ?: x ?: 1;              /* to the right, as ?: is */
    void *v = p ?: 0;                   /* a pointer and a null pointer constant */
    (void) r; (void) m; (void) n; (void) v;
}
_Static_assert((5 ?: 6) == 5, "the condition");
_Static_assert((0 ?: 6) == 6, "the other");
