/* expect: a case value must be an integer constant expression */
int g(int x)
{
    switch (x) {
    case (1, 2):                /* the comma is no operator of a constant */
        break;
    }
    return 0;
}
