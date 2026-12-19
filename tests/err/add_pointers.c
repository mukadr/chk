/* expect: '+' needs numbers, or a pointer and an integer */
int *f(int *p, int *q)
{
    return p + q;       /* two addresses have no sum */
}
