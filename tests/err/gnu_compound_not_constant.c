/* options: -std=gnu11 */
/* expect: the initialization of 'q' is not a constant, which an object of static storage duration needs */
/* A compound literal in a block is no constant if an item isn't, though its own initialization needs none there. */
struct P { int x, y; };
int g;
void f(void)
{
    static struct P q = (struct P) { g, 2 };
}
