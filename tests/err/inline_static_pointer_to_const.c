/* expect: 'p' is a modifiable static object, which the inline definition of 'f', of external linkage, can't define */
inline int f(void)
{
    static const int *p;                /* what it points to is const, but p isn't */

    return p == 0;
}
