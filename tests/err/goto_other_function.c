/* expect: label 'retry' is not defined in this function */
void f(void)
{
retry:
    ;
}

void g(void)
{
    goto retry;             /* a label belongs to its function: f's retry is out of reach */
}
