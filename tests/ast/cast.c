/* A cast is '(' type-name ')' before an operand; the token after the '(' tells it from a parenthesized expression. */
typedef int T;

int main(void)
{
    int x;
    char *s;

    x = (T) - 1;            /* T is a type: a cast of -1 */
    x = (x) - 1;            /* x is not: a subtraction */
    s = (char *) 0;
    x = (int) (char) x;     /* the operand of a cast may be a cast */
    x = (long) x * 2;       /* a cast binds tighter than any binary operator: ((long) x) * 2 */
    x = (int) x++;          /* and a postfix operator tighter still: (int) (x++) */
    return (int) sizeof (T);
}
