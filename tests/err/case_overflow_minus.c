/* expect: the value of '-' overflows its type, 'int' */
int g(int x)
{
    switch (x) {
    case -2147483647 - 2:
        break;
    }
    return 0;
}
