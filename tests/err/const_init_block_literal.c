/* expect: the initialization of 'p' is not a constant, which an object of static storage duration needs */
void h(void)
{
    static int *p = &(int) { 1 };       /* in a block, a compound literal is automatic */
    (void) p;
}
