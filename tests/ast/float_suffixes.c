/* Floating suffixes: f or F for float, l or L for long double. The suffix stays part of the constant. */
int main(void)
{
    float f;
    long double ld;

    f = 1.5f;
    f = 1.F;                /* the '.' already makes it floating, so F is a suffix */
    f = 1e5f;               /* an exponent then a suffix */
    ld = 2e3L;
    ld = .5l;
    f = 0x1f;               /* hex: f is a digit, not a suffix */
    ld = 10L;               /* no '.' or exponent: an integer, and L means long */
    return 0;
}
