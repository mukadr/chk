/* A parameter's specifiers may hold a storage class, as a declaration's do. */
int sum(register int n, register const char *s);
int apply(int (*f)(register int), int (register int));  /* also in a function type's parameters */

int sum(register int n, register const char *s)
{
    return n + s[0];
}

int main(void)
{
    return sum(1, "a") + (int) (int (*)(register int)) 0;
}
