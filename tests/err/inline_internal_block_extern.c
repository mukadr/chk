/* expect: 'g' has internal linkage, which the inline definition of 'f', of external linkage, can't refer to */
static int g;
inline int f(void)
{
    extern int g;                       /* the static g, so internal */

    return g;
}
