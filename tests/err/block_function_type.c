/* expect: 'f' is declared again with another type: the first is on line 2 */
int f(int);

void g(void)
{
    int f(long);                /* a function declared in a block means the file's f */
}
