int main(void)
{
    int i = 0;
    int sum = 0;

    while (i < 10) {
        sum = sum + i;
        i = i + 1;
    }

    while (i)
        i = i - 1;

    while (0)
        ;

    while (i < 3)
        if (i == 1)
            i = i + 2;
        else
            i = i + 1;

    return sum;
}
