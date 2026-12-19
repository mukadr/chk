/* C99: __func__ is declared in every function body, as a static const char array of its name. */
const char *name(void)
{
    return __func__;                /* declared at the brace above */
}

int same(const char *s)
{
    const char *start = __func__;   /* each function has its own, at its own brace */

    {
        return s == __func__;       /* so does an inner block */
    }
}
