/* A tag is declared again, or defined, only where C lets it be. */
struct S;
struct S { int x; };            /* the body of the S declared above */
struct S *p;

union U { int i; float f; };

void f(void)
{
    union S { int y; } u;       /* a new tag in a new scope may be of another kind */
    struct U { int z; } s;      /* and so may this one, hiding the file's union U */
    {
        struct S { long w; } t; /* a struct S again, inside the block's union S */
    }
}

void g(void)
{
    struct S;                   /* hides the file's S, for a body of the block's own */
    struct S { char c; } v;
}

enum E { A };
enum E e = A;
