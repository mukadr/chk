/* options: -std=gnu11 */
/* expect: the initialization of 'q' is not a constant, which an object of static storage duration needs */
/* A designated item counts too. */
struct P { int x, y; };
void f(void)
{
    int l = 0;
    static struct P q = (struct P) { .y = l };
}
