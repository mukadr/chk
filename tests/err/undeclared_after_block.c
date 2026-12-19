/* expect: 'inner' undeclared */
int f(void)
{
    {
        int inner = 1;
    }
    return inner;   /* its scope ended with its block */
}
