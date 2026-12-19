/* A division by zero makes no constant, so this size is a variable one, as GCC has it, which a block may have. */
void f(void)
{
    int a[1 / 0];
}
