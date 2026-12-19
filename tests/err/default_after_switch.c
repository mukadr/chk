/* expect: 'default' outside a switch */
int f(int n)
{
    switch (n)
        n++;
    default:            /* the switch's body was the one statement before */
        return n;
}
