/* A switch with no case labels yet: its body is any statement, like a loop's. */
int main(void)
{
    int x;

    switch (x) {
        x = 1;
        break;              /* break leaves the switch */
    }
    switch (x + 1, x)       /* the expression may use the comma operator */
        x = 2;
    switch (x)
        ;

    return x;
}
