/* expect: 'case' outside a switch */
int f(int n)
{
    while (n) {
    case 1:             /* a loop is not a switch, even though break works in both */
        n--;
    }
    return n;
}
