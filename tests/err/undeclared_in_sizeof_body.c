/* expect: 'M' undeclared */
int f(void)
{
    return sizeof (struct S { int a[M]; });     /* the body is the sizeof's: its names are checked */
}
