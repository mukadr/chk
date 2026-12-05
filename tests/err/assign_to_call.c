/* expect: lvalue required as left operand of assignment */
/* f is a name, but f() is a call: its result cannot be assigned to */
int f(void);

int main(void)
{
    f() = 1;
    return 0;
}
