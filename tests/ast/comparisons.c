/* Comparisons and the logical operators give an int. */
struct S;

int f(int i, double d, double _Complex z, int *p, int *q, const int *cp, void *vp, struct S *s, struct S *t,
    int (*fp)(void), int (*gp)(void))
{
    char a[2];

    i < d;                      /* real numbers */
    p < q;                      /* pointers to compatible types */
    p >= cp;                    /* whatever their qualifiers */
    s <= t;                     /* incomplete types too */
    a > a;                      /* an array is a pointer to its first element here */
    z == d;                     /* == takes complex numbers, unlike < */
    p != vp;                    /* a pointer to an object, and void * */
    fp == gp;                   /* pointers to functions may be equal, though not ordered */
    p == 0;                     /* a null pointer constant: typed once constants are evaluated */
    p && d;                     /* && and || take any scalars */
    z || fp;
    return 0;
}
