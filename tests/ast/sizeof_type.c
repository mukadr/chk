/* sizeof (type-name): the token after the '(' tells a type from an expression. */
typedef unsigned long T;

int main(void)
{
    int x;

    x = sizeof (int);
    x = sizeof (char **);   /* the stars alone make an abstract declarator */
    x = sizeof (T);         /* a typedef name is a type, too */
    x = sizeof (T *) + 1;   /* (sizeof (T *)) + 1 */
    x = sizeof (x)++;       /* (x) is an expression, and ++ still applies to it: sizeof ((x)++) */
    return x;
}

void f(int T)
{
    T = sizeof (T);         /* the parameter hides the typedef: an expression */
}
