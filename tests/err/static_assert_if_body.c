/* expect: expected a statement, found a declaration */
/* An assertion is a declaration, and the body of an if is a statement. */
void f(int c)
{
    if (c)
        _Static_assert(1, "x");
}
