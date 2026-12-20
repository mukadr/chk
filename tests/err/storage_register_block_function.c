/* expect: 'h' is a function declared in a block, which can't be 'register': only extern */
void g(void)
{
    register int h(void);
}
