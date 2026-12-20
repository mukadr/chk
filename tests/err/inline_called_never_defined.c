/* expect: 'f' is declared inline, of external linkage, but never defined in the file */
inline int f(void);

int g(void)
{
    return f();                         /* a call doesn't define it */
}
