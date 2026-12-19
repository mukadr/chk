/* expect: 'break' outside a loop or a switch */
void f(int n)
{
    while (n)
        n--;
    break;              /* the loop ended at its body: this one is after it */
}
