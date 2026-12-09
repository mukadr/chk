/* expect: expected a statement, found a declaration */
/* a label marks a statement, and a declaration is not one: write out: ; int x; */
int main(void)
{
    goto out;
out:
    int x;
    return 0;
}
