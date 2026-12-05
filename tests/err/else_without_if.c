/* expect: expected expression, found 'else' */
int main(void)
{
    int x;
    x = 1;
    else
        x = 2;
    return x;
}
