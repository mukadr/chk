/* expect: '<<' needs integer operands */
int f(int n)
{
    return n << 2.0;    /* the count must be an integer too */
}
