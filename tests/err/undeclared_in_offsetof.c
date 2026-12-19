/* expect: 'i' undeclared */
struct s { int a[4]; };
int f(void)
{
    return __builtin_offsetof(struct s, a[i]);
}
