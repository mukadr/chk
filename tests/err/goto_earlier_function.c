/* expect: label 'end' is not defined in this function */
void f(void)
{
    goto end;               /* the end below is g's, not f's */
}

void g(void)
{
end:
    ;
}
