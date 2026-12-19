/* expect: a case value must be an integer constant expression */
int g(int x)
{
    switch (x) {
    case x:                     /* a variable is no constant */
        break;
    }
    return 0;
}
