/* + and - with a pointer, where ptrdiff_t is long. */
/* options: --target=x86_64-linux */
struct S { int x; };

void f(int *p, int *q, const int *cp, char c, unsigned long n, struct S *s, int (*ap)[3])
{
    int a[4];

    p + 1;                      /* a pointer and an integer: the pointer's type */
    1 + p;                      /* in either order for + */
    p - n;                      /* any integer type */
    p + c;
    cp + 1;                     /* what it points to keeps its const */
    a + 1;                      /* an array is a pointer to its first element */
    s + 1;                      /* a complete struct has a size */
    ap + 1;                     /* a pointer to an array steps over whole arrays */
    p - q;                      /* two pointers: their distance, a ptrdiff_t */
    p - cp;                     /* whatever the qualifiers of what they point to */
    a - p;
}
