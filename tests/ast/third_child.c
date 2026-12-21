/* options: --target=x86_64-linux */
/* A definition comes before its operands in the dump, an else arm after them. */
int f(int x)
{
    if (x)
        return x ? sizeof(struct S { int a; }) : 0;
    else
        return 1;
}
