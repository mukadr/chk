/* expect: 'n' is a modifiable static object, which the inline definition of 'f', of external linkage, can't define */
inline int f(int x)
{
    if (x) {
        static int n;                   /* in a block inside the body */

        return n;
    }
    return 0;
}
