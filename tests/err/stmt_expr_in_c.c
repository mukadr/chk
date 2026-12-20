/* expect: expected expression, found '{' */
/* C has no statement expressions: they are GNU C's. */
int f(void)
{
    return ({ 1; });
}
