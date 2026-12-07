/* expect: lvalue required as unary '&' operand */
/* & takes a cast-expression, so (int) x parses as its operand, but a cast is a value with no address */
int main(void)
{
    int x;

    return *&(int) x;
}
