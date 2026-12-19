/* expect: '<' compares pointers to different types, or to functions */
int f(int *p, long *q)
{
    return p < q;       /* int and long are different types, though both are integers */
}
