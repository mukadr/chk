/* __func__ is a static array (C99 6.4.2.2), so its address is an address constant, which may initialize a static pointer: the kernel's tracepoint strings take it so. */
const char *where(void)
{
    static const char *name = __func__;
    static const char *rest = &__func__[1];
    static const char *end = __func__ + 2;

    return name != rest ? end : name;
}
