/* An array of unknown size is complete once a declaration gives its size, or an initializer does. */
extern int a[];
int a[3];                               /* a is an int [3] from here on */
static const char name[] = "chk";       /* the initializer gives it 4 elements */
int b[] = { 1, 2 };
unsigned long sizes = sizeof a + sizeof name + sizeof b;

void f(void)
{
    extern int a[];                     /* still the file's a, which has 3 elements */
    extern int a[];                     /* and so does this one, through the one above */

    sizes = sizeof a;
}
