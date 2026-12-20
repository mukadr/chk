/* expect: the return makes an integer from a pointer */
int f(int *p)
{
    while (p != 0) {
        if (*p)
            return p;           /* in a nested statement too */
    }
    return 0;
}
