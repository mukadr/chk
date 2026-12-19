/* expect: unary '*' needs a pointer operand */
int f(int *p)
{
    return **p;         /* *p is an int: the second * has no pointer */
}
