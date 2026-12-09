/* A typedef name can be a label: labels have a name space of their own. */
typedef int T;
typedef int U;

int main(void)
{
T:                          /* first in the block, where a declaration could start */
    goto U;
    {
        U x;                /* still a declaration: no ':' after the type */

    U:                      /* after a statement, where a declaration would be an error */
        x = 1;
    }
    return 0;
}
