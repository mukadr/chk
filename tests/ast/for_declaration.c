/* C99: the first part of a for header may be a declaration, scoped to the loop. */
typedef int T;

int main(void)
{
    int sum = 0;

    for (int i = 0; i < 3; i++)
        sum += i;
    for (int i = 0, j = 10; i < j; i++, j--)    /* several declarators */
        ;
    for (const unsigned long n = 2; ; )         /* only the init part */
        break;
    for (T T = 0; T < 3; T++)   /* T is a variable in the header and the body... */
        sum = sum * T;
    T x = sum;                  /* ...and a type again after the loop */
    for (int k = 0; k < 2; k++) {
        int k2 = k;             /* the body may be a block with its own declarations */
        sum += k2;
    }
    return x;
}
