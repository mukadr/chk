/* expect: exponent has no digits */
/* an e after the digits starts an exponent, and an exponent needs digits */
int main(void)
{
    double d;

    d = 1e;
    return 0;
}
