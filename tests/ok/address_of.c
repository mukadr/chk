/* & takes the address of any lvalue but a bit-field or a register variable, or a part of one. */
struct T { int b : 3; int m; int a[2]; } t, *tp = &t;

void g(register struct T *rp)
{
    register int r = 0;
    int *p;

    p = &t.m;                   /* a member that is no bit-field */
    p = &t.a[1];
    p = &rp->m;                 /* rp is register, but what it points to isn't */
    p = &(*rp).m;
    (void) r;
}
