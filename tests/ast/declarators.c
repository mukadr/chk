/* Several declarators in one declaration: each gets its own var node and its own stars. */
int a, *b, **c;
int *d, e;          /* the classic trap: only d is a pointer, e is a plain int */
char *name, *value;
int *f(void);       /* a function declarator stands alone */

int main(void)
{
    int x = 1, y, *p = &x;  /* each declarator may have its own initializer */
    int i, j;

    i = j = 0;
    return x + y + *p;
}
