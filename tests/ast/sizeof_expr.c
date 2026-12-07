/* sizeof applied to an expression is a unary operator, so it binds tighter than any binary one. */
int f(void);

int main(void)
{
    int x, *p;

    x = sizeof x + 1;       /* (sizeof x) + 1 */
    x = sizeof (x) * 2;     /* the parentheses belong to the operand: (sizeof (x)) * 2 */
    x = sizeof *p;          /* prefix operators nest: sizeof (*p) */
    x = sizeof -x;
    x = sizeof f();         /* a postfix operator binds tighter still: sizeof (f()) */
    x = sizeof x++;         /* sizeof (x++) */
    return sizeof sizeof x; /* right recursion, like the other prefix operators */
}
