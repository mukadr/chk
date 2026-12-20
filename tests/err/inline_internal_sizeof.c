/* expect: 'g' has internal linkage, which the inline definition of 'f', of external linkage, can't refer to */
static int g;
inline int f(void)
{
    return sizeof g;                    /* a reference, though nothing is read */
}
