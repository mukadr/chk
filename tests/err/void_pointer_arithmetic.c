/* expect: arithmetic on a pointer to an incomplete type */
void *f(void *p)
{
    return p + 1;       /* GCC takes a void's size as 1, an extension */
}
