/* A global takes an initializer, as a local does. */
int x = 1;
int *p = &x, n = 2;         /* each declarator has its own */
int f(void), y = 3;         /* a function, then an initialized variable */
char *s = "text", c = 'c';
long big = 1L << 20;
int (*fp)(void) = f;        /* a pointer to a function is an object */

int main(void)
{
    int t = (1, 2);         /* the comma operator needs parentheses here; at file scope it is no constant */

    return x + y + t;
}
