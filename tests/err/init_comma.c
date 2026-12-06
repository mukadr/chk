/* expect: expected identifier, found '2' */
/* An initializer is an assignment-expression, so the comma ends it; what follows must be a declarator, and 2 is not. */
int main(void)
{
    int x = 1, 2;
    return x;
}
