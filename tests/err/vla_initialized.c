/* expect: 'a' is a variable length array, which can't be initialized */
void f(int n)
{
    int a[n] = { 1 };
}
