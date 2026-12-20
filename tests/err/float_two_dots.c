/* expect: '1.2.3' is not a valid number */
/* 1.2.3 is one pp-number (C99 6.4.8), and no constant: a constant has one '.' only */
int main(void)
{
    double d;

    d = 1.2.3;
    return 0;
}
