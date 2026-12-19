/* expect: 'v' is not a member of the struct */
int f(void)
{
    struct { int u; } un;
    return un.v;        /* an untagged struct has no name to give */
}
