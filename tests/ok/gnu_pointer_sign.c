/* options: -std=gnu11 */
/* In GNU C a pointer converts as if by assignment to one whose integer type differs only in signedness, as GCC has it with a warning the kernel turns off: char and unsigned char, int and unsigned, long and unsigned long. In an assignment, an argument, an initializer and a return. */
int *pi;
unsigned *pu;
char *pc;
unsigned char *puc;
signed char *psc;
long *pl;
unsigned long ul;
void ctake(const char *);
unsigned char *give(void) { return pc; }
void f(void)
{
    char *init = puc;
    pi = pu;
    pc = psc;
    puc = psc;
    pl = &ul;
    ctake(puc);         /* the const is added, as ever */
    (void)init;
}
