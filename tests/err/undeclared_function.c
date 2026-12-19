/* expect: 'g' undeclared */
int f(void)
{
    return g();     /* C89 took g as a function returning int; C99 declares nothing by itself */
}
