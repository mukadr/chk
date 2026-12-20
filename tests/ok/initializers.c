/* A scalar, struct or union given an expression takes it as if by assignment. */
struct S { int x; } s;
int a[3];
const int ci = 1;

int i = 1.5;                    /* numbers convert */
int *p = 0;                     /* a null pointer constant */
void *v = a;                    /* an array is a pointer to its first element */
const char *str = "abc";        /* a string, as a pointer */
char buf[] = "abc";             /* an array is for "Initializer design" */
struct S t = { 1 };             /* and so is a brace list */

void f(void)
{
    struct S u = s;             /* a compatible struct */
    const struct S cu = s;      /* the variable's own qualifier doesn't count */
    const int *cp = &ci;
    int *const q = p;
    _Bool b = p;
    int (*fp)(void) = (void *) 0;
}
