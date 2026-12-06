/* expect: lvalue required as unary '&' operand */
/* a constant is a value, not an object, so it has no address */
int main(void)
{
    int *p;

    p = &1;
    return 0;
}
