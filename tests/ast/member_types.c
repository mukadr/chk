/* s.x and p->x: the member's type, linked to its field, with the struct's qualifiers added. */
struct L;
struct T {
    int x;
    struct {                    /* anonymous: its members are T's */
        int y;
        union { long z; };
    };
    const char c;
    int a[2];
    struct L *next;
};
struct L { struct T t; };       /* the body comes after a declaration of the tag */

void f(struct T t, struct T *tp, const struct T *cp, volatile struct T *vp, struct L *lp)
{
    struct T ta[2];
    struct { int u; } un;       /* untagged */

    t.x;
    t.y;                        /* found in the anonymous struct */
    t.z;                        /* two levels down */
    tp->x;
    (*tp).x;                    /* the same member */
    cp->x;                      /* the struct's const goes on the member */
    vp->y;
    t.c;                        /* and a member keeps its own */
    t.a;                        /* an array member is an array */
    ta->x;                      /* an array is a pointer to its first element */
    t.next->t.x;                /* the body of L is the second declaration of its tag */
    lp->t.c;
    un.u;
}
