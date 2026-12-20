/* expect: 'f' can't be declared 'register' at file scope */
register int f(void)
{
    return 0;
}
