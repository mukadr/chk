int main(void)
{
    int a = 1;
    int b = 0;
    int x;

    if (a)
        x = 1;

    if (a == b) x = 2; else x = 3;

    if (a) {
        x = 4;
    } else if (b) {
        x = 5;
    } else {
        x = 6;
    }

    /* dangling else: the else belongs to the inner if */
    if (a)
        if (b)
            x = 7;
        else
            x = 8;

    if (x = a)
        ;

    return x;
}
