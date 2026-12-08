/* goto names a label. Labels come in a later step; the grammar doesn't need them here. */
typedef int T;

int main(void)
{
    int x;

    if (x)
        goto out;           /* whether out exists is for the semantic phase */
    goto T;                 /* labels have their own name space: a typedef name is fine */
    goto x;                 /* so is a variable's name */
    return 0;
}
