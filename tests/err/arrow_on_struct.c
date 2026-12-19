/* expect: '->' needs a pointer to a struct or union on its left */
struct T { int x; };
int f(struct T t)
{
    return t->x;        /* a struct needs . */
}
