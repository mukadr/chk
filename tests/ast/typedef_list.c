/* One typedef can declare several names, each with its own stars, as vars do. */
typedef int T, *P, **PP;    /* only P and PP are pointers */

T x;
P p;
PP pp;

void f(void)
{
    typedef long L, *LP;    /* a list in a block, too: both typedef nodes join the block */
    L l;
    LP lp;
}
