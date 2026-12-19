/* expect: the value of '*' overflows its type, 'int' */
int g(int x)
{
    switch (x) {
    case 65536 * 32768:
        break;
    }
    return 0;
}
