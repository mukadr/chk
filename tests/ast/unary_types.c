/* The type of a unary operator: + - ~ ! * and &. */
/* options: --target=x86_64-linux */
int f(int);

void g(char c, unsigned short us, _Bool b, unsigned u, long l, float x, double _Complex z, const int *p, void *vp)
{
    const int cx = 1;
    int a[3];

    -c;                         /* below int's rank: promoted to int */
    +us;                        /* unsigned short too: int holds all its values */
    -b;                         /* and _Bool */
    ~u;                         /* unsigned int is not promoted */
    -l;                         /* nor long */
    -x;                         /* nor float: the promotions are of integers */
    -z;                         /* a complex number is arithmetic */
    !p;                         /* ! gives int */
    !a;                         /* an array is a pointer to its first element here */
    *p;                         /* what p points to, const included: it is an lvalue */
    -*p;                        /* but its value is not const */
    *a;                         /* the first element */
    &a;                         /* & takes the array itself: a pointer to it */
    &cx;                        /* and keeps the const */
    &*p;
    f;
    *f;                         /* a function is a pointer to it, so * gives the function back */
    **f;                        /* again */
    &f;                         /* a pointer to the function */
    *vp;                        /* void: an expression whose value is not used */
}
