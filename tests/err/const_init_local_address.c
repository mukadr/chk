/* expect: the initialization of 'p' is not a constant, which an object of static storage duration needs */
void h(void)
{
    int x;
    static int *p = &x;                 /* x lives only while h runs */
    (void) p;
}
