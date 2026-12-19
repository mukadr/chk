/* expect: 'a' is declared again with another type: the first is on line 2 */
int a[3];
void f(void)
{
    extern int a[2 + 2];        /* the same object as the file's a, with another size */
}
