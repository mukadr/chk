/* expect: an index must be an integer */
int f(int *p, int *q)
{
    return p[q];        /* *(p + q): two pointers have no sum */
}
