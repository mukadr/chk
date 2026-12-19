/* expect: the value of '*' overflows its type, 'long long' */
int g(long long x)
{
    switch (x) {
    case 4294967296LL * 4294967296LL:
        break;
    }
    return 0;
}
