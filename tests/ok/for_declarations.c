/* A for header declares objects, with no storage class but auto or register; a tag declared outside may be used there. */
struct S { int x; };

void f(void)
{
    for (int i = 0, j = 1; i < j; i++)
        ;
    for (auto int i = 0; ;)
        break;
    for (register int i = 0; ;)
        break;
    for (struct S *p = 0; ;)            /* the S above: no tag is declared here */
        break;
    for (struct { int x; } s = { 0 }; s.x < 1; s.x++)   /* no tag at all */
        ;
}
