/* expect: division by zero in a constant expression */
int g(int x)
{
    switch (x) {
    case 1 / 0:
        break;
    }
    return 0;
}
