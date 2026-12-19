/* expect: '&&' needs scalar operands: numbers or pointers */
struct S { int x; };
int f(struct S s, int i)
{
    return i && s;
}
