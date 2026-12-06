/* A typedef name stands for its type: the dump shows the type, not the name. */
typedef int T;
typedef unsigned long *P;
T x;
P p;                /* p is a pointer to unsigned long */
T *f(T a, P);

T main(void)
{
    T y;            /* a typedef name starts a declaration inside a block, too */
    P *q;           /* the stars add to the typedef's own: q has two */

    y = x;
    return y;
}
