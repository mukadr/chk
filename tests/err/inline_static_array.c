/* expect: 'n' is a modifiable static object, which the inline definition of 'f', of external linkage, can't define */
inline int f(void)
{
    static int n[2];                    /* an array of modifiable ints */

    return n[0];
}
