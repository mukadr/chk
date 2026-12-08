/* expect: expected '(', found 'x' */
/* the expression after switch needs parentheses, as in a while */
int main(void)
{
    int x;

    switch x {
    }
    return 0;
}
