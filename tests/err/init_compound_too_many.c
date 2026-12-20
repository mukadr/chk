/* expect: the initialization of a compound literal has more items than the object takes */
struct P { int x, y; };
int f(void)
{
    return ((struct P) { 1, 2, 3 }).x;
}
