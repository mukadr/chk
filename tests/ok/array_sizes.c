/* An array's size is an integer greater than zero; one that is no constant is for a block's object. */
int a[3];
int a[3];                       /* the same size again */
int b[];
int b[2 + 1];                   /* an unknown size, then a known one */
int c[sizeof (int)];
int c[4];                       /* sizeof's value waits for the layout of types: not compared */
int d[(char) 2];                /* any integer type */
int e[2147483647u + 1u];        /* unsigned arithmetic wraps: still greater than zero */
typedef int T[1 ? 2 : 3];

int f(int n, int m[n], int p[*]);   /* a parameter may be variably modified, even at file scope */

void g(int n)
{
    int v[n];                   /* a variable length array */
    int w[n * (1 / 0)];         /* no constant, so the division is no error here */
    int (*p)[n];                /* a pointer to one */
    static int (*q)[n];         /* a static object may point to one */
    typedef int U[n];           /* a block's typedef may be one */
    int x[(n, 2)];              /* a comma makes no constant */
}
