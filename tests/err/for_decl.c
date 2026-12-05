/* expect: expected expression, found 'int' */
int main(void)
{
    int sum = 0;

    /* C99 allows a declaration here; C89 does not */
    for (int i = 0; i < 10; i = i + 1)
        sum = sum + i;
    return sum;
}
