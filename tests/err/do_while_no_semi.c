/* expect: expected ';', found 'return' */
int main(void)
{
    int i = 0;
    do
        i = i + 1;
    while (i < 10)
    return i;
}
