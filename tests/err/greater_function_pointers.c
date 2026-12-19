/* expect: '>' compares pointers to different types, or to functions */
int f(int (*a)(void), int (*b)(void))
{
    return a > b;       /* functions may be equal, but have no order */
}
