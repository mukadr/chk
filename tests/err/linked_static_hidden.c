/* expect: 's' has external linkage here, but internal linkage on line 2 */
static int s;

void f(void)
{
    int s;
    {
        extern int s;           /* the static s is hidden, so this one is external */
    }
}
