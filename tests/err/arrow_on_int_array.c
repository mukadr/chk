/* expect: '->' needs a pointer to a struct or union on its left */
int f(void)
{
    int a[2];
    return a->x;        /* a is a pointer here, but to an int */
}
