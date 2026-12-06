/* expect: lvalue required as left operand of assignment */
/* += stores into its left side just like =, so it needs an lvalue too */
int main(void)
{
    int a;

    a + 1 += 2;
    return a;
}
