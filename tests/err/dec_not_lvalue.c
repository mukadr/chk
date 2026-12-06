/* expect: lvalue required as decrement operand */
/* a-- is a value, not a variable, so it cannot be decremented again */
int main(void)
{
    int a;

    --a--;
    return a;
}
