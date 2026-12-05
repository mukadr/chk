/* expect: lvalue required as left operand of assignment */
/* In C (unlike C++) this is (a ? b : c) = 1, and a conditional is not an lvalue. */
int main(void)
{
    int a;
    int b;
    int c;

    a ? b : c = 1;
    return 0;
}
