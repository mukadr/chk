/* expect: 'y' is declared inline, which only a function can be */
void g(void)
{
    inline int y;
}
