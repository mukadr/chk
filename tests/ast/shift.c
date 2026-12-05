/* Shifts sit between additive and relational. */
int main(void)
{
    int a;
    int b;
    int c;

    a << b + c;     /* + binds tighter: a << (b + c), a common surprise */
    a + b >> c;     /* (a + b) >> c */
    a < b << c;     /* << under < */
    a >> b >= c;    /* >> under >=: the scanner tells >> and >= apart */
    a << b << c;    /* left: (a << b) << c */
    a <= b;         /* still one token: <= */
    return a >> 1;
}
