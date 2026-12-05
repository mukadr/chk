/* The operator that binds tighter sits deeper in the tree. */
int f(int a);

int main(void)
{
    int a;
    int b;
    int c;

    a + b * c;          /* * under + */
    (a + b) * c;        /* parentheses make no node; they only move + under * */
    -a * b;             /* unary binds tighter than * */
    !f(a) + 1;          /* a call binds tighter than unary ! */
    a < b == b < c;     /* relational under equality */
    a == b && b != c;   /* equality under && */
    a || b && c;        /* && under || */
    a = b || c;         /* assignment is lowest of all */
    return a + b < c;
}
