/* Each name used in an expression is linked to the declaration it means: the dump shows where. */
int x;
enum { B = 2 };

int f(int n, int a[])
{
    void *self = &self;         /* a name's scope begins after its declarator: this is itself */
    enum { B = B + 1 };         /* and an enumerator's after its value: that B is the outer one */
    int i;

    x = n;                      /* the global, and the parameter */
    {
        int x = B;              /* the inner enumerator */
        a[0] = x;               /* the block's own x hides the global */
    }
    for (int i = 0; i < 1; i++) /* the for header's i hides the one above, */
        x = i;
    a[1] = i;                   /* until the loop ends */
    return f(x, a);             /* the function itself, declared by its declarator */
}
