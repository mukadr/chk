/* expect: 'a' is static, so its size must be a constant */
void f(int n)
{
    static int a[n];
}
