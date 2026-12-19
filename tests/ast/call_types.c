/* A call has the type its function returns. */
struct S { int x; };
int f(int);
const int h(void);
void v(void);
struct S s(void);
char *(*pick(int))(void);

void t(int (*fp)(int), int (**fpp)(int))
{
    f(1);                       /* a function */
    fp(1);                      /* a pointer to one: a function is a pointer to itself here anyway */
    (*fp)(1);                   /* * gives the function, which is a pointer again */
    (**fp)(1);
    (*fpp)(1);
    h();                        /* without the qualifiers of its return type */
    v();                        /* void */
    s();                        /* a struct, complete here */
    pick(1)();                  /* a call of what a call returns */
}
