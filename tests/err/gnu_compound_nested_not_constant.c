/* options: -std=gnu11 */
/* expect: the initialization of 'q' is not a constant, which an object of static storage duration needs */
/* Nor if an item in braces of their own isn't. */
struct P { int a[2]; };
void f(void)
{
    int l = 0;
    static struct P q = (struct P) { { 1, l } };
}
