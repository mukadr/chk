/* const and volatile among the type specifiers, in any position. */
const int c;
int const ci;               /* the same type: the qualifier may follow */
volatile unsigned long v;
unsigned const long ucl;    /* a qualifier may even split the specifiers */
const volatile char cv;
volatile const char vc;     /* printed in one order: const volatile */
int constant;               /* starts like a keyword, but is an identifier */

int f(const int n, volatile double);

int main(void)
{
    const char ch;
    int x;

    x = (const int) ch;
    return sizeof (volatile long) + x;
}
