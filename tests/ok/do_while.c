int main(void)
{
    int i = 0;

    do {
        i = i + 1;
    } while (i < 10);

    do
        i = i - 1;
    while (i);

    do ; while (0);

    /* the body can itself be a while loop */
    do
        while (i < 3)
            i = i + 1;
    while (i < 3);

    return i;
}
