/* (void) says a function takes no parameters; a definition names each of its parameters, a declaration needn't. */
typedef void V;
int none(void);
int none2(V);                           /* a typedef for void will do */
int some(int, char *);                  /* a declaration may leave names out */
int (*fp)(void);
int (*g(int x))(int);                   /* the inner (int) is a type: no name needed there */

int none(void)
{
    return 0;
}

int (*g(int x))(int)
{
    (void) x;
    return 0;
}

int varargs(int n, ...)
{
    return n;
}
