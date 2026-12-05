/* Every control-flow statement, and how its parts are laid out. */
int main(void)
{
    int i;
    int n;

    if (i)
        n = 1;
    if (i < 2)
        n = 2;
    else
        n = 3;

    while (i < 10)
        i = i + 1;

    /* the body comes first in the source and in the tree */
    do {
        i = i - 1;
    } while (i);

    for (i = 0; i < 10; i = i + 1) {
        if (i == 5)
            break;
        continue;
    }

    /* a missing part is an empty node, so these two dump differently */
    for (i = 0; ; )
        ;
    for (; i; )
        ;

    return n;
}
