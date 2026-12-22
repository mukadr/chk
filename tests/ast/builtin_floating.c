/* options: -std=gnu11 */
/* GNU C: the built-ins on floating numbers. An infinity or a NaN is a constant of its type, and a test takes a number of any
   real floating type, and gives an int. */
float inf = __builtin_inff();
long double nan = -__builtin_nanl("");
int constant = __builtin_signbit(-1.0) + __builtin_isnan(__builtin_nan("0x1"));     /* a constant one's is a constant */
enum { E = __builtin_isfinite(1.0f), F };                                           /* whose value isn't known yet */
int f(float a, double b, long double c, const char *s)
{
    b = __builtin_nan(s);                                                           /* the string may be any */
    return __builtin_isnan(a) || __builtin_isinf(b) || __builtin_isinf_sign(b) || __builtin_isnormal(c);
}
_Static_assert(__builtin_clrsb(0) == 31 && __builtin_clrsb(-1) == 31 && __builtin_clrsb(1) == 30, "the sign's copies");
_Static_assert(__builtin_clrsb(-0x7fffffff - 1) == 0 && __builtin_clrsbll(-256) == 55, "as GCC folds them");
