/* expect: what is called is not a function or a pointer to one */
int f(int (**fpp)(int))
{
    return fpp(1);      /* a pointer to a pointer to a function: one * short */
}
