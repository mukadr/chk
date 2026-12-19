/* expect: '-' needs numbers, a pointer and an integer, or two pointers */
int *f(int *p)
{
    return 1 - p;       /* unlike +, - doesn't take its operands in either order */
}
