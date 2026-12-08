/* Floating constants with a fraction: the '.' is what makes a number floating. */
int main(void)
{
    double d;

    d = 1.5;
    d = 1.;                 /* no digits after the '.' */
    d = .5;                 /* no digits before it: a '.' then a digit starts a number */
    d = 08.5;               /* 08 alone is a bad octal constant, but this is not octal at all */
    d = 0.;
    d = 3.14159 * 2. - .5;
    d = d+.5;               /* .5 is one token, not '.' and 5 */
    return sizeof 1.5;
}
