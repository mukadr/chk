/* expect: lvalue required as left operand of assignment */
/* x is a name, but -x is an operator applied to it */
int main(void)
{
    int x;

    -x = 1;
    return x;
}
