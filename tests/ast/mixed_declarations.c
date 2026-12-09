/* C99: declarations and statements may come in any order in a block. */
typedef int T;
typedef int U;

int main(void)
{
    int x = 1;

    x = x + 1;
    int y = x * 2;          /* a declaration after a statement */
    y++;
    T * p;                  /* T is a type, so this declares p, after statements too */
    p = &y;
    struct S { int a; } s;  /* a struct body as well */
    s.a = *p;
    {
        x = 0;
        int z = x;          /* in an inner block */
        z--;
    }
T:                          /* a label on an empty statement... */
    ;
    U u = 0;                /* ...and a declaration after it */
    return u + s.a;
}
