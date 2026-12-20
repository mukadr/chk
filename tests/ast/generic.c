/* C11's _Generic selects the association of its controlling expression's type, as a value has it, or the default; it is what that one is: a constant, a null pointer constant, an lvalue. */
int i;
const int ci;
char a[4];
void f(void);
int x = _Generic(i, int: 1, long: 2);
int y = _Generic(ci, int: 1, const int: 2);         /* the value's type: const goes */
int z = _Generic(a, char *: 1, default: 2);         /* an array converts to a pointer */
int w = _Generic(f, void (*)(void): 1, default: 2); /* and a function too */
int v = _Generic(1.0, double: 1, float: 2, default: 3);
char c[_Generic(i, int: 4, default: 1)];            /* a constant when what it selects is */
void *q = _Generic(i, int: 0);                      /* a null pointer constant too */
int *p = &_Generic(i, int: i);                      /* and an lvalue */
void g(void)
{
    _Generic(i, int: i) = 3;
    _Generic(a, char *: a, default: "s")[0] = 'x';  /* its type is what it selects, an array here */
    (void) (f == _Generic(i, int: (void *) 0));     /* a null pointer constant, which a function compares with */
}
