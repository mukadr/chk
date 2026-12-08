/* expect: expected identifier, found '1' */
/* goto takes a label's name, not an expression */
int main(void)
{
    goto 1;
}
