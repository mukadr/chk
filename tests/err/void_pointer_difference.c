/* expect: arithmetic on a pointer to an incomplete type */
long f(void *p, void *q)
{
    return p - q;
}
