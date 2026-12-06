/* expect: \x used with no following hex digits */
int main(void)
{
    char c = '\xg';

    return c;
}
