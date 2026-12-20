/* options: -fms-extensions */
/* With -fms-extensions any struct or union may be an anonymous member: by its tag, through a typedef, or with a body and a tag. */
struct A { int a; };
typedef struct { long t; } T;
union U { short u; };

struct S {
    struct A;                           /* by its tag */
    T;                                  /* through a typedef */
    union U;
    struct B { char b; };               /* a tag and a body: the tag is declared too */
    int own;
} s;

int f(void)
{
    struct B *p = 0;

    return s.a + s.t + s.u + s.b + s.own + (p == 0);
}
