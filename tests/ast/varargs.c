/* A '...' at the end of a parameter list takes any number of arguments more (C89). */
int printf(const char *fmt, ...);
int sum(int n, ...);
int (*fp)(const char *, ...);           /* in a function type, printed back */
void g(int (*handler)(int, ...));

int sum(int n, ...)                     /* a definition: the ... declares no name */
{
    return n;
}

int main(void)
{
    return printf("%d %d\n", 1, sum(2, 3, 4));
}
