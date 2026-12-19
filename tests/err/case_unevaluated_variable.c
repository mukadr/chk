/* expect: a case value must be an integer constant expression */
int g(int x)
{
    switch (x) {
    case 1 || x:                /* x is never evaluated, but it is still no constant */
        break;
    }
    return 0;
}
