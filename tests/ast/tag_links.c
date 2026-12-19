/* Each struct, union or enum is linked to the node of its tag: the dump shows where, after an @. */
typedef int T;

struct list {
    struct list *next;          /* the body declares its tag first: this is the list being defined */
} head;

struct pair;                    /* declares the tag alone */
struct pair *before;            /* links to the struct pair; above, before the body */
struct pair {                   /* the body declares pair again: its node links to the first */
    int a, b;
};
struct pair after;              /* still the first node: one pair, however often declared */

struct T {                      /* tags and typedef names are apart: T is still a type below */
    T x;
};
T t;
struct T st;

struct outer {
    struct inner { int x; } in; /* a body is not a scope: inner is declared at file scope */
};
struct inner i2;

struct { int y; } anon;         /* an untagged struct links to its own body */
union u { int i; float f; } un;
enum e { E1, E2 } en;
enum e en2;

struct later const;             /* not struct later; alone, so a use: it declares later, and its node links there */
struct later *l;

void f(struct proto *p);        /* proto is declared in f's parameter list, and gone after it */
struct proto *outside;          /* so this declares another one, at file scope */

int main(void)
{
    struct list *p;             /* the list at file scope */
    struct pair;                /* hides the file's pair, before a pair of the block's own */
    struct pair *q;
    struct local *r;            /* no local in scope: this declares one, in this block */

    {
        struct list { int z; } l;   /* an inner list, with a body of its own */
        struct local *s;        /* the block's local, from further out */
    }
    p = &head;
    return 0;
}
