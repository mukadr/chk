/* expect: 'n' undeclared */
int f(void)
{
    return sizeof (int[n]);     /* a size inside a type name is an expression too */
}
