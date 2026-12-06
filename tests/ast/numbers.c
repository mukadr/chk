/* Integer constants in all three bases. The dump shows them as written; their values come later. */
int main(void)
{
    int x;

    x = 0x1F;       /* hex */
    x = 0XabC;      /* X and the digits may be either case */
    x = 017;        /* octal: a leading 0 */
    x = 0;          /* strictly speaking, 0 is an octal constant too */
    x = 00;
    x = 1234;       /* decimal */
    return 0x10 + 010 + 10;
}
