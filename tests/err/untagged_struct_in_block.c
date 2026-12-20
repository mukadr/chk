/* expect: a struct with no tag and no declarator declares nothing */
void f(void)
{
    struct { int x; };                  /* in a block too: only in a struct is it a member */
}
