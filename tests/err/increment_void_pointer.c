/* expect: arithmetic on a pointer to an incomplete type */
void f(void *p)
{
    p++;                /* steps of no size */
}
