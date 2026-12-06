/* expect: invalid suffix "LL" on integer constant */
/* long long and its LL suffix arrived in C99 */
int main(void)
{
    long x = 10LL;

    return 0;
}
