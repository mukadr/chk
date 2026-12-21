/* __func__ is an array of the function's name with its '\0', so its size is known: each function's own. */
void f(void)
{
    _Static_assert(sizeof __func__ == 2, "f and its '\\0'");
}

void longer_name(void)
{
    _Static_assert(sizeof __func__ == 12, "longer_name and its '\\0'");
    {
        _Static_assert(sizeof __func__ == 12, "the same one in an inner block");
    }
}
