/* expect: exponent has no digits */
/* the sign belongs to the exponent, so digits must still follow it: this is not 1e - x */
int main(void)
{
    double x;

    x = 1e-x;
    return 0;
}
