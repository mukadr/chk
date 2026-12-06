/* expect: lvalue required as left operand of assignment */
/* *p is an lvalue, but *p + 1 is a sum */
int main(void)
{
    int *p;

    *p + 1 = 2;
    return 0;
}
