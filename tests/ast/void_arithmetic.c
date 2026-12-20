/* options: -std=gnu11 */
/* In GNU C, void and a function have the size 1, as GCC has it: a pointer to either steps by bytes, and sizeof and __alignof__ take them. */
void *p, *q;
const void *cp;
void (*fp)(void);
long f(void)
{
    p = p + 1;
    p++;
    p -= 2;
    fp = fp + 1;                        /* a function pointer too */
    return (p - q) + (p - cp);          /* a difference, of qualified void too */
}
unsigned long s = sizeof (void) + sizeof (int (void)) + sizeof *p;
unsigned long a = __alignof__(void) + __alignof__(int (void));
