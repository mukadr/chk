/* a[i] is a postfix operator, and names an element: an lvalue. */
int a[10], m[2][3], *p;
int *f(void);               /* returns a pointer, which can be indexed */

int main(void)
{
    int i;

    a[0] = 1;               /* an element can be assigned to */
    m[1][2] = a[i + 1];     /* m[1][2] is (m[1])[2]: indexing chains to the left */
    p[i]++;                 /* a pointer can be indexed too, and the element incremented */
    i = *a + -a[0];         /* binds tighter than a prefix operator: -(a[0]) */
    i = f()[a[1]];          /* follows a call, and the index may itself index */
    i = a[i, 0];            /* the index is a full expression: the comma is an operator */
    return &a[1] != p;      /* & needs an lvalue, and a[1] is one */
}

int b[sizeof a[0]];         /* the dump prints an index inside an array size back as C */
