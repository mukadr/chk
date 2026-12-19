/* + and - take a pointer as well as numbers: they are not only arithmetic. */
int f(int *p, int *q, int a[])
{
    int *r = p + 1;
    int *s = 2 + q;             /* the integer may come first */
    int *t = a - 1;             /* an array parameter is a pointer */
    return (int)(p - q) + *r + *s + *t;     /* two pointers into one array have a difference */
}
