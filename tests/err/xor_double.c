/* expect: '^' needs integer operands */
void f(double x)
{
    1 ^ x;              /* the right operand counts as well as the left */
}
