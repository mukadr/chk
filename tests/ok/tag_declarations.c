/* A declaration with no declarator declares a tag or an enum's constants; inside a struct, an untagged struct is an anonymous member. */
struct S;                               /* the tag S */
struct S { int x; };
union U { int i; double d; };
enum { RED, GREEN };                    /* no tag, but its enumerators */
struct { int n; } v;                    /* no tag, but a declarator */
struct A { int k; struct { int a, b; }; };  /* an anonymous member (C11) */

void f(void)
{
    struct S;                           /* a new S, in the block */
    enum { BLUE };
}
