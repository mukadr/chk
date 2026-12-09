/* C99: a repeated qualifier is the same as one. */
const const int a;
const int const b;
volatile const volatile int c;
int *const const p;                 /* after a star too */
typedef const int CI;
const CI d;                         /* and through a typedef: still const int */

int main(void)
{
    return (int) sizeof (const const char *volatile volatile);
}
