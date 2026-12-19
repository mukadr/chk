/* expect: unary '-' needs an arithmetic operand */
int f(int *p)
{
    return -p != 0;     /* a pointer has no negative */
}
