/* expect: 'h' is a function declared in a block, which can't be 'static': only extern */
void g(void)
{
    static int h(void);
}
