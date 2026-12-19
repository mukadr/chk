/* expect: a shift by a count that is negative or not below the width of 'int' */
int g(int x)
{
    switch (x) {
    case 1 >> -1:
        break;
    }
    return 0;
}
