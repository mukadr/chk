/* expect: arithmetic on a pointer to an incomplete type */
void f(void *p)
{
    p[0];               /* a void has no size to step over */
}
