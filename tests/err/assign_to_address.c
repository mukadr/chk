/* expect: lvalue required as left operand of assignment */
/* &x is the address of x, a value: it names no object, so it cannot be assigned to */
int main(void)
{
    int x;
    int *p;

    &x = p;
    return 0;
}
