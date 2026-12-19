/* goto names a label, which may come after it. */
typedef int T;

int main(void)
{
    int x;

    if (x)
        goto out;           /* a label further down */
    goto T;                 /* labels have their own name space: a typedef name is fine */
    goto x;                 /* so is a variable's name */
out:
T:
x:
    return 0;
}
