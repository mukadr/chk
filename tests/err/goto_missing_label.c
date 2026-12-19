/* expect: label 'done' is not defined in this function */
int f(int n)
{
    if (n < 0)
        goto done;
    return n;
}
