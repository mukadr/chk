/* expect: '|' needs integer operands */
void f(int *p)
{
    p | 1;              /* a pointer's bits need a cast to an integer first */
}
