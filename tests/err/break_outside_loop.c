/* expect: 'break' outside a loop or a switch */
int f(int n)
{
    if (n)
        break;          /* an if is not a loop */
    return n;
}
