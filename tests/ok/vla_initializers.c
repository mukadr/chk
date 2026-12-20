/* A variable length array takes no initializer, but a pointer to one may, and a fixed array may hold values known only when run. */
void f(int n)
{
    int (*p)[n] = 0;                    /* a pointer, whose size is fixed */
    int a[2] = { n, n + 1 };            /* the values vary, not the size */
    int *q = (int [2]) { n };
    int (*r)[n] = (int (*)[n]) { 0 };   /* a compound literal may point to one */
    int v[n];                           /* no initializer */

    (void) p;
    (void) a;
    (void) q;
    (void) r;
    (void) v;
}
