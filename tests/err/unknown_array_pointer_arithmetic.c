/* expect: arithmetic on a pointer to an incomplete type */
extern int (*p)[];
void f(void)
{
    p + 1;              /* an array of unknown size has no size either */
}
