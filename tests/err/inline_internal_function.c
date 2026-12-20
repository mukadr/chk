/* expect: 'g' has internal linkage, which the inline definition of 'f', of external linkage, can't refer to */
static int g(void)
{
    return 0;
}
inline int f(void)
{
    return g();
}
