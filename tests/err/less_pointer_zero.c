/* expect: '<' needs real numbers or two pointers */
int f(int *p)
{
    return p < 0;       /* 0 is a null pointer only for == and != */
}
