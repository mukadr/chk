/* expect: expected expression, found '}' */
/* a label must be followed by a statement: in C89 it can't end a block */
int main(void)
{
    goto out;
out:
}
