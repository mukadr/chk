/* expect: '%=' needs integer operands */
void f(double d)
{
    d %= 2;             /* %= takes what % takes, and the error names %= */
}
