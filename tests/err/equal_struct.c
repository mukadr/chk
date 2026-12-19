/* expect: '==' needs numbers or two pointers */
struct S { int x; };
int f(struct S a, struct S b)
{
    return a == b;      /* structs are not compared as a whole */
}
