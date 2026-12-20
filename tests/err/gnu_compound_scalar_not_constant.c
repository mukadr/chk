/* options: -std=gnu11 */
/* expect: the initialization of 'j' is not a constant, which an object of static storage duration needs */
/* A scalar compound literal is the constant its item is, or none. */
void f(void)
{
    int l = 0;
    static int j = (int) { l };
}
