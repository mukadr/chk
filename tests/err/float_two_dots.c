/* expect: expected ';', found '.3' */
/* a constant has one '.' only: 1.2 ends there, and .3 starts the next constant */
int main(void)
{
    double d;

    d = 1.2.3;
    return 0;
}
