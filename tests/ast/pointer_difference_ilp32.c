/* Where long has 32 bits, ptrdiff_t is an int. */
/* options: --target=i386-linux */
void f(char *p, char *q)
{
    p - q;
}
