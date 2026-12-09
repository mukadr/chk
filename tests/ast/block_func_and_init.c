/* A function and an initialized variable in one declaration keep their own parts. */
void g(void)
{
    int f(int a), x = 1;    /* f keeps its parameter; only x has an initializer */
    int (*fp)(int) = f;     /* a pointer to a function is an object: it may be initialized */
}
