/* The typedef keeps the outer tag even inside the scope of a second definition. */
typedef struct S Outer;
struct S { int x; };
int f(Outer *p)
{
    struct S;
    struct S { int y; } q;
    q.y = p->x;
    return q.y;
}
