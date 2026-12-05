/* expect: lvalue required as left operand of assignment */
int main(void)
{
    int x;
    return x + 1 = 2;
}
