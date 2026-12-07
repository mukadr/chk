/* expect: lvalue required as left operand of assignment */
/* a cast makes a new value; it does not name x any more */
int main(void)
{
    int x;

    (int) x = 1;
    return x;
}
