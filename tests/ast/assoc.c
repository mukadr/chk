/* Which way operators of the same level group. */
int f(int a);

int main(void)
{
    int a;
    int b;
    int c;

    a - b - c;      /* left: (a - b) - c */
    a / b * c;      /* left: (a / b) * c */
    a < b < c;      /* left: (a < b) < c */
    a = b = c;      /* right: a = (b = c) */
    -!a;            /* prefix operators nest to the right: -(!a) */
    f(a)(b);        /* calls chain to the left: (f(a))(b) */
    return 0;
}
