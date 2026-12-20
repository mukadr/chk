/* expect: the initialization of 'z' is not a constant, which an object of static storage duration needs */
void h(int n)
{
    static int z = sizeof (int [n]);    /* computed when run */
    (void) z;
}
