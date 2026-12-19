/* expect: a left shift of a negative value */
int g(int x)
{
    switch (x) {
    case -1 << 1:               /* undefined in C99 (6.5.7) */
        break;
    }
    return 0;
}
