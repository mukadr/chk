/* expect: 'w' is not a member of 'struct T' */
struct T { int x; };
int f(struct T t)
{
    return t.w;
}
