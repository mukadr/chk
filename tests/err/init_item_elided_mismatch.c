/* expect: the initialization of 'q' makes an integer from a pointer */
struct P { int x, y; };
struct Q { struct P p; int n; };
int *ip;
struct Q q = { ip };                    /* fills q.p.x, an int, not q.p */
