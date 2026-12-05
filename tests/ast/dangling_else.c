/* An else belongs to the nearest if that has none yet. */
int main(void)
{
    int a;
    int b;
    int x;

    /* the indentation lies: this else is the inner if's */
    if (a)
        if (b)
            x = 1;
    else
        x = 2;

    /* braces close the inner if, so here the else is the outer if's */
    if (a) {
        if (b)
            x = 3;
    } else
        x = 4;

    return x;
}
