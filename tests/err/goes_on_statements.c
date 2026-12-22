/* expect: 'break' outside a loop or a switch */
/* expect: 'continue' outside a loop */
/* expect: 'case' outside a switch */
/* expect: 'default' outside a switch */
/* expect: case value 1 is already used on line 24 */
/* expect: a case value must be an integer constant expression */
/* expect: a second 'default' in one switch: the first is on line 27 */
/* expect: label 'l' is defined twice in one function */
/* expect: 'local' is declared twice in one scope */
/* expect: 'return' with no value */
/* expect: the return makes an integer from a pointer */
/* expect: the condition of 'if' must be a scalar */
/* expect: label 'nowhere' is not defined in this function */
/* expect: 'return' with a value */
/* chk goes on after an error in a statement, into the statements inside it, and to the end of the function */
struct S { int m; };
int f(int a, int *p, struct S s)
{
    break;
    continue;
    case 1: a = 1;
    default: a = 2;
    switch (a) {
    case 1:
    case 1: a = 2;
    case a: a = 3;
    default:
    default: break;
    }
l:
l:  a = 1;
    int local;
    int local;
    if (a)
        return;
    if (s) {
        return p;
    }
    goto nowhere;
}
void g(void)
{
    return 1;
}
