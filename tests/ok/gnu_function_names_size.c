/* options: -std=gnu11 */
/* In GNU C __FUNCTION__ and __PRETTY_FUNCTION__ are the function's name too, as GCC has them in C, so their size is the same. */
void tick(void)
{
    _Static_assert(sizeof __FUNCTION__ == 5, "");
    _Static_assert(sizeof __PRETTY_FUNCTION__ == 5, "");
}
