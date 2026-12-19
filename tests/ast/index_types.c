/* a[i] is the element: *(a + i). */
struct S { int x; };

void t(int *p, const int *cp, char c, unsigned long n, struct S *s, int (*ap)[3])
{
    int a[3];
    int m[2][3];

    a[1];                       /* an array is a pointer to its first element here */
    1[a];                       /* either operand may be the pointer: *(1 + a) */
    p[c];                       /* any integer type indexes */
    p[n];
    cp[0];                      /* the element keeps its const: it is an lvalue */
    m[1];                       /* an element of an array of arrays is an array */
    m[1][2];
    s[0];
    ap[0];                      /* through a pointer to an array: a whole array */
    ap[0][1];
}
