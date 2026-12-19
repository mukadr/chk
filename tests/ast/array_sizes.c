/* An array size is a constant-expression. The dump prints it back as C, with parentheses
   around every operand that is not a single token, so the grouping shows. */
typedef char T;

int a[2 * 3 + 1];           /* (2 * 3) + 1 */
int b[2 * (3 + 1)];
int c[sizeof (int) * 4];
int d[sizeof a / sizeof *a];
int e[(long) 'x' << 1];
int f[1 ? 2 : 3];
int h[sizeof "ab" "c"];
int n(int, int);

void fn(void)
{
    int g[(1, 2)];          /* a comma needs parentheses here, and keeps them in the dump */
    int k[n(1, (2, 3))];    /* no constants: variable length arrays, which a block may have */
    int T[sizeof (T)];      /* inside its own declarator T is still the type: sizeof (char) */
    int n[sizeof (T)];      /* now T is the array, so this is sizeof T */
}
