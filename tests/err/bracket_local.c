/* expect: 'a' has static or a qualifier in brackets, which only a parameter's outermost array can have */
void f(void)
{
    int a[const 3];
}
