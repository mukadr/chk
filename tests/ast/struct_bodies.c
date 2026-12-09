/* A struct body lists its members, as field nodes under a struct node. */
typedef int T;

struct S {
    int x;
    char *name, buf[16];    /* several declarators, as in any declaration */
    T T;                    /* a member's name hides nothing: T is still a type... */
    T *next;                /* ...as this field shows */
    int (*cmp)(struct S *, struct S *);
};

struct P { int x, y; } origin, *corner;    /* the struct node comes before the vars */
typedef struct L { T len; } L;            /* and before a typedef */
struct R { int w; } area(struct R r);      /* and before a function */

int main(void)
{
    struct B { char c; };   /* in a block too */
    struct B b;

    return (int) sizeof (struct Q { int q; });    /* a body in a type name makes no node */
}
