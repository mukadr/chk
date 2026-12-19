/* expect: arithmetic on a pointer to an incomplete type */
void *f(void *p)
{
    return 1 + p;       /* the pointer is checked on either side of + */
}
