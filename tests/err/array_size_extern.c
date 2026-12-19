/* expect: 'a' has linkage, so it can't be variably modified */
void f(int n)
{
    extern int a[n];
}
