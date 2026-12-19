/* expect: the value of '-' overflows its type, 'long long' */
int g(long long x)
{
    switch (x) {
    case -9223372036854775807LL - 2:
        break;
    }
    return 0;
}
