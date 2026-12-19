/* expect: what is called is not a function or a pointer to one */
int f(void)
{
    return (1)(2);      /* grammatically a call */
}
