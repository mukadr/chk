/* options: -std=gnu11 */
/* GNU C's asm: a template, and in extended asm its outputs, inputs and what else it changes, each section after a ':' and any of them empty. At file scope it takes no qualifiers. */
asm(".globl x");
static inline unsigned swab32(unsigned val)
{
    asm("bswapl %0" : "=r" (val) : "0" (val));
    return val;
}
void f(void)
{
    int x = 0, a[2];
    asm volatile("" : : : "memory");
    __asm__ __volatile__("nop");
    asm inline volatile ("" ::: "cc", "memory");
    asm("" : [o] "=r"(x), "=m"(a) : [i] "r"(x + 1), "i"(4));
    asm("" "nop" : );
}
