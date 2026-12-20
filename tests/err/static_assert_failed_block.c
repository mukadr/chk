/* expect: static assertion failed: "in a block" */
/* And so is one in a block, wide message and all. */
void f(void)
{
    _Static_assert(1 - 1, L"in a block");
}
