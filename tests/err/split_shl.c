/* expect: expected expression, found '<' */
/* << is one token only when its two characters touch */
int main(void)
{
    int a;

    return a < < 1;
}
