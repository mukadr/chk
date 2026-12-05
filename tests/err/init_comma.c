/* expect: expected ';', found ',' */
/* An initializer is an assignment-expression, so the comma ends it; 2 is not a declarator. */
int main(void)
{
    int x = 1, 2;
    return x;
}
