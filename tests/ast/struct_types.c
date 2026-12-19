/* struct S names a type by its tag: a use with no S in scope declares it, and its body may come later. */
typedef int U;

struct S;                   /* declares only the tag: a struct node */
struct S *p;
struct S s, *ps[2];
const struct S cs;          /* qualifiers go with a struct, before or after it */
struct S volatile vs;
typedef struct S S;         /* tags and typedef names don't clash */
S *t;

struct T f(struct S *, struct T x);

int main(void)
{
    struct S;
    struct S *U;            /* after a struct, a name is declared: U hides the typedef */
    struct S *q;

    q = (struct S *) 0;
    return sizeof (struct S *) + sizeof q;
}

struct S { int x; };        /* s, cs and vs above are tentative definitions: this completes them */
