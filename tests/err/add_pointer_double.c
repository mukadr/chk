/* expect: '+' needs numbers, or a pointer and an integer */
int *f(int *p)
{
    return p + 1.0;     /* elements are counted in integers */
}
