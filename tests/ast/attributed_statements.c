/* options: -std=gnu11 */
/* GNU C: attributes may start a block item. Before ; they make a null statement keep them, as the kernel's fallthrough; is; before a declaration, they go to what it declares. */
int g(int);
int f(int x)
{
    switch (x) {
    case 1:
        x++;
        __attribute__((fallthrough));   /* a null statement with an attribute, the kernel's fallthrough; */
    case 2:
        __attribute__((fallthrough));   /* where only a statement may go */
    case 3:
        break;
    }
    __attribute__((unused)) int y;      /* attributes that start a declaration go to it */
    __attribute__((unused)) static int z, *w;
    if (x)
        __attribute__((fallthrough));
    return x;
}
