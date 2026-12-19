/* expect: '-' subtracts pointers to different types */
long f(int *p, long *q)
{
    return p - q;       /* no common element to count */
}
