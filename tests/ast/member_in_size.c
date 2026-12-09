/* A member access in an array size is printed back whole in the dump, with its '.' or '->'. */
struct S { int x; struct S *next; } s, *p;
int a[sizeof s.x];
int b[sizeof p->next->x];               /* a chain */
int c[sizeof (&s)->x + 1];              /* on a parenthesized operand */
int d[sizeof s.next[0].x];              /* mixed with an index */
