/* expect: a case value must be an integer constant expression */
int g(int x)
{
    switch (x) {
    case 1.0:                   /* a floating constant is one only under a cast */
        break;
    }
    return 0;
}
