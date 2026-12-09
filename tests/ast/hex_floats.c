/* C99: hexadecimal floating constants. The exponent, after p, is a power of 2 and is required. */
double a = 0x1.8p3;         /* 1.5 * 2^3 = 12 */
double b = 0x.8p-1;         /* no digits before the point */
double c = 0x10.p+2;        /* none after it */
double d = 0X1P10;          /* no point at all: the p makes it floating */
float e = 0x1.fp0f;         /* f is a digit before the p, a suffix after the exponent */
long double g = 0xA.Bp1L;
int h = 0x1f;               /* without a p or a point, still an integer */
