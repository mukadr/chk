/* Every statement 28a puts in the tree. */
int f(int a, int b);

int main(void)
{
    int x;
    int y = 1;      /* the initializer is the var's child */
    {
        int z;      /* a nested block has its own declarations */
        ;
    }
    x = f(y, 2);    /* an expression statement wraps its expression in expr */
    f(1, 2);
    ;               /* the empty statement is a node too */
    return x;
}

void g(void)
{
    while (1) {     /* break and continue only in a loop: the semantic phase checks it */
        break;
        continue;
    }
    return;
}
