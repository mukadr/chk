/* expect: 'a' is a variable length array, which can't be initialized */
void f(int n)
{
    int a[2][n] = { { 1 } };            /* the inner size varies */
}
