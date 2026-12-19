/* An assignment has its left operand's type; ++ and -- their operand's; a comma its right operand's. */
/* options: --target=x86_64-linux */
void f(char c, int i, double d, int *p, const int *cp, _Bool b)
{
    volatile int v;
    int a[3];

    i = d;                      /* the left type, whatever the right one */
    v = i;                      /* without its qualifiers: a value, not an lvalue */
    c += 1;                     /* the left type, not promoted */
    d *= i;
    p += 1;                     /* a pointer and an integer */
    p -= c;
    cp = p;
    c++;                        /* ++ and -- keep the type too */
    --d;
    p++;
    b++;
    v--;
    i, d;                       /* the right operand's value */
    i, a;                       /* where an array is a pointer */
}
