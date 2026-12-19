/* expect: an index must be an integer */
int f(int a[], double d)
{
    return a[d];        /* elements are counted in integers */
}
