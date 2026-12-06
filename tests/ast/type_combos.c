/* Type specifiers combine in any order; the dump prints each type's canonical name. */
unsigned u;                 /* unsigned int */
unsigned int ui;
long unsigned int lui;      /* unsigned long: the order doesn't matter */
int long il;                /* long */
signed s;                   /* signed alone means int */
char c;
signed char sc;             /* char, signed char and unsigned char are three different types */
char signed cs;
unsigned char uc;
short sh;
signed short int ssi;       /* short */
unsigned short us;
long l;
signed long int sli;        /* long */
unsigned long ul;
int signedness;             /* starts like a keyword, but is an identifier */

unsigned long hash(unsigned char, short int len);

int main(void)
{
    long unsigned total = 0;

    return total;
}
