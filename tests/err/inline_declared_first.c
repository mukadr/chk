/* expect: 'n' is a modifiable static object, which the inline definition of 'f', of external linkage, can't define */
inline int f(void);                     /* every declaration inline: still an inline definition */
inline int f(void)
{
    static int n;

    return n;
}
