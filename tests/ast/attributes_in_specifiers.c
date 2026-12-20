/* options: -std=gnu11 */
/* GNU C's attributes may stand anywhere among the declaration specifiers, and belong to each name declared: the arguments are expressions, which need declare nothing. */
typedef struct {
    int __attribute__((aligned(sizeof(int)))) counter;
} atomic_t;
static __attribute__((unused, __noinline__)) int f(__attribute__((unused)) int a), g;
__attribute__((section(".data"), )) __attribute__(()) const char c;
typedef __attribute__((__mode__(__DI__))) int di;
__attribute__((const)) __attribute((nothrow, noinline())) int k(void);
void h(void)
{
    __attribute__((format(printf, 1, 2))) extern int pr(const char *, ...);
    int n = sizeof(__attribute__((aligned(8))) long);
}
