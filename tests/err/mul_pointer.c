/* expect: '*' needs arithmetic operands */
void f(int *p)
{
    p * 2;              /* a pointer can be added to, not multiplied */
}
