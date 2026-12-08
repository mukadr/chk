/* expect: expected ':', found '=' */
/* a case value is a constant-expression, which leaves out assignment */
int main(void)
{
    int x;

    switch (x) {
    case x = 1:
        break;
    }
    return 0;
}
