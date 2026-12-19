/* expect: '==' compares pointers to different types */
int f(int *p, long *q)
{
    return p == q;
}
