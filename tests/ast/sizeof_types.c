/* options: --target=x86_64-linux */
/* sizeof is a size_t, here an unsigned long, whatever it measures. */
struct B { int w : 3; int n; } b;
struct S;
int a[3];
int f(void);

void t(int n)
{
    unsigned long z;

    z = sizeof a;                   /* not converted: the whole array, not a pointer */
    z = sizeof (int [n]);           /* a variable length array has a size too, if not a constant one */
    z = sizeof &f;                  /* a pointer to a function is an object */
    z = sizeof b.n;                 /* a member that is no bit-field */
    z = sizeof (b.w + 0);           /* a bit-field's value is an int like any other */
    z = sizeof (struct S *);        /* a pointer to an incomplete struct is complete */
    z = sizeof "abc";
    z = sizeof sizeof a;
}
