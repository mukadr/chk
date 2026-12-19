/* expect: '.' needs a struct or union on its left */
struct T { int x; };
int f(struct T *p)
{
    return p.x;         /* a pointer needs -> */
}
