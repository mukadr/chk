/* expect: division by zero in a constant expression */
int g(int x)
{
    switch (x) {
    case 1 % (2 - 2):
        break;
    }
    return 0;
}
