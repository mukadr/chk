/* options: -std=gnu11 */
/* In GNU C an integer cast of a pointer made of an integer constant is folded, as GCC has it, so it may be a case value: the kernel's case (unsigned long) SEND_SIG_NOINFO, where SEND_SIG_NOINFO is ((struct kernel_siginfo *) 0). The address is as wide as a pointer, and the cast cuts it as it would any integer. */
struct kernel_siginfo;
#define SEND_SIG_NOINFO ((struct kernel_siginfo *) 0)
#define SEND_SIG_PRIV   ((struct kernel_siginfo *) 1)
enum { THREE = (unsigned long)(void *)(1 + 2) };
_Static_assert((unsigned long)(void *)-1 == ~0UL, "as wide as a pointer");
_Static_assert((unsigned char)(void *)300 == 44, "cut by the cast");
int kind(struct kernel_siginfo *info)
{
    switch ((unsigned long) info) {
    case (unsigned long) SEND_SIG_NOINFO:
        return 0;
    case (unsigned long) SEND_SIG_PRIV:
        return 1;
    }
    return THREE;
}
