/* expect: an array size must be greater than zero, not -1 */
void f(int n)
{
    int a[n][-1];               /* the outer size is no constant, the inner one is */
}
