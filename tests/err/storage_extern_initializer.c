/* expect: 'x' is declared extern in a block, where it can't have an initializer */
void g(void)
{
    extern int x = 1;
}
