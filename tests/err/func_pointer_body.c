/* expect: expected ';', found '{' */
/* fp is a pointer to a function, not a function, so it can't have a body */
int (*fp)(void)
{
    return 0;
}
