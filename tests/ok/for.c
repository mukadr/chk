int main(void)
{
    int i;
    int sum = 0;

    for (i = 0; i < 10; i = i + 1)
        sum = sum + i;

    for (i = 0; i < 10; i = i + 1) {
        sum = sum - i;
    }

    /* every part is optional */
    for (;;)
        ;
    for (i = 0;;)
        ;
    for (; i < 10;)
        i = i + 1;
    for (;; i = i + 1)
        ;

    for (i = 0; i < 3; i = i + 1)
        for (sum = 0; sum < 3; sum = sum + 1)
            ;

    return sum;
}
