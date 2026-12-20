/* options: --parse-only */
/* With --parse-only the tree is as the parser leaves it: names are linked, but no expression has a type. */
int x;

int main(void)
{
    return x + 1;
}
