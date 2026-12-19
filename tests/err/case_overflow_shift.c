/* expect: the value of '<<' overflows its type, 'int' */
int g(int x)
{
    switch (x) {
    case 1 << 31:               /* into the sign bit */
        break;
    }
    return 0;
}
