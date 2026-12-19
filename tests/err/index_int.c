/* expect: only an array or a pointer can be indexed */
int f(int i)
{
    return i[i];        /* neither is an array or a pointer */
}
