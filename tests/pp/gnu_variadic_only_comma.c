/* options: -std=gnu11 */
/* In GNU C, a ',' before '##' and a variadic macro's only parameter goes when that parameter's argument is empty, as the kernel's __CLOBBERS_MEM() needs: with a named parameter before it, only a left-out argument drops it, as GCC does. */
#define ONLY(clb...) "memory", ## clb
#define ONLY_VA(...) "memory", ## __VA_ARGS__
#define NAMED(a, clb...) a, ## clb
1: ONLY()
2: ONLY_VA()
3: ONLY(y)
4: NAMED(x)
5: NAMED(x,)
