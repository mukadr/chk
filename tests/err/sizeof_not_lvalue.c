/* expect: lvalue required as left operand of assignment */
/* sizeof x is a value, not an object, so nothing can be stored in it */
int main(void)
{
    int x;

    sizeof x = 1;
    return x;
}
