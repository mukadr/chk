/* The comma operator: the lowest level of all, and left associative. */
int f(int a, int b);
int g(int a);

int main(void)
{
    int a;
    int b;
    int c;
    int x = (a, b);     /* an initializer needs parentheses around a comma */

    a, b, c;            /* left: (a, b), c */
    a = 1, b = 2;       /* = binds tighter than , */
    f(a, b);            /* a comma between arguments separates them: two arguments */
    g((a, b));          /* in parentheses it is the operator: one argument */
    a ? b, c : x;       /* the middle of ?: is a full expression, comma included */
    for (a = 0, b = 10; a < b; a = a + 1, b = b - 1)
        ;
    return a, b;
}
