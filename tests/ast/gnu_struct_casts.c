/* options: -std=gnu11 */
/* In GNU C a struct or union may be cast to its own type, qualified or not, as GCC has it: the kernel casts a bpfptr_t to the sockptr_t it is. */
typedef struct { void *kernel; int is_kernel; } sockptr_t;
typedef sockptr_t bpfptr_t;
union U { int i; double d; } u;
const sockptr_t fixed;
int copy(sockptr_t p);
int f(bpfptr_t dst)
{
    u = (const union U) u;
    (sockptr_t) fixed;                  /* from a const one too */
    return copy((sockptr_t) dst);
}
