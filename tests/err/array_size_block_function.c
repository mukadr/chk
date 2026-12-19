/* expect: 'g' has linkage, so it can't be variably modified */
void f(int n)
{
    int (*g(void))[n];          /* a function declared in a block has linkage */
}
