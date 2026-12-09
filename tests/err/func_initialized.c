/* expect: a function can't be initialized */
/* f is a function, not an object, so it has nothing to initialize */
void g(void)
{
    int f(int a) = 1;
}
