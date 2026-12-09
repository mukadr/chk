/* long long (C99): two longs make a type of their own, in any order and with the same companions as long. */
long long a;
long long int b;
signed long long c;
long int long d;            /* any order: the specifiers are counted */
unsigned long long e;
long unsigned long int f;
const long long g;
long long *p, arr[2];

int main(void)
{
    e = 1ULL;
    a = 1LL + 2ll;          /* LL or ll */
    e = 3uLL + 4llu + 5LLU; /* u before or after, either case */
    e = 0xffULL + 017LL;    /* hex and octal too */
    return (int) (long long) sizeof (unsigned long long);
}
