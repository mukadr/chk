/* ++ and --, prefix and postfix. */
int main(void)
{
    int a;
    int b;

    a++;
    b--;
    ++a;
    --b;
    a+++b;          /* the scanner takes the longest token: (a++) + b */
    -a++;           /* postfix binds tighter than prefix: -(a++) */
    ++a + b--;
    (a)++;          /* parentheses keep a name assignable */
    - -a;           /* with a space these are two minus signs, not -- */
    a = b++;
    return ++a;
}
