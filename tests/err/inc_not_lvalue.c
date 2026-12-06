/* expect: lvalue required as increment operand */
/* ++ stores into its operand, so a constant cannot be one */
int main(void)
{
    1++;
    return 0;
}
