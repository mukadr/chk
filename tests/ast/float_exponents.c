/* Exponents: an e or E makes a number floating, with or without a '.'. */
int main(void)
{
    double d;

    d = 1e10;               /* no '.' at all: the exponent alone makes it floating */
    d = 1.5e-3;
    d = .5E+2;
    d = 1.e2;               /* a fraction with no digits after the '.', then the exponent */
    d = 08e1;               /* not a bad octal constant: the e makes it floating */
    d = 2e3-1;              /* the exponent's sign comes right after the e; here '-' is a minus */
    d = 1e+1+1;
    d = 0x1e;               /* hex: here e is a digit, not an exponent */
    return 0;
}
