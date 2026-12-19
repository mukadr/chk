/* expect: '%' needs integer operands */
double f(double x)
{
    return x % 2;       /* fmod is the floating remainder */
}
