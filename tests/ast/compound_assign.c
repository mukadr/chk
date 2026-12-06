/* Compound assignment: one assign node, with the operator in its token. */
int main(void)
{
    int a;
    int b;
    int c;

    a += 1;
    a -= 1;
    a *= 2;
    a /= 2;
    a %= 3;
    a &= b;
    a ^= b;
    a |= b;
    a <<= 1;        /* three characters, one token */
    a >>= 1;
    a += b -= c;    /* right: a += (b -= c) */
    a *= b + c;     /* the whole right side first: a = a * (b + c), not a * b + c */
    a=-b;           /* = then -b: in pre-standard C, =- was the old spelling of -= */
    a-=-b;          /* -= then -b */
    return a;
}
