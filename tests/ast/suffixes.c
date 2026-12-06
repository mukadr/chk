/* Integer suffixes: u, l, or one of each in either order and either case. */
int main(void)
{
    long x;

    x = 10u;
    x = 10U;
    x = 10l;
    x = 10L;        /* L is easier to tell from 1 than l is */
    x = 10ul;
    x = 10LU;       /* either order */
    x = 10uL;       /* mixed case is fine too */
    x = 0x1Fu;      /* hex and octal take suffixes as well */
    x = 017L;
    x = 0xful;      /* f is a hex digit; the suffix starts at u */
    return 0;
}
