/* expect: a case value must be an integer constant expression */
int g(int x)
{
    switch (x) {
    case 1 ? 2 : x:             /* the arm ?: doesn't take must be a constant too */
        break;
    }
    return 0;
}
