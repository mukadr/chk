/* options: -std=gnu11 */
/* In GNU C, an address cast to an integer as wide as a pointer is still an address constant, as GCC has it: the kernel's __ADDRESSABLE keeps (void *)(uintptr_t)&x in a static object. */
typedef unsigned long uintptr_t;
int x;
int arr[4];
static void *p = (void *)(uintptr_t)&x;
static unsigned long u = (unsigned long)&x;
static long l = (long)arr;
static unsigned long long q = (unsigned long long)&x + 4;   /* plus an integer constant */
static void *r = (void *)((uintptr_t)&x - 8);
void f(void)
{
    static void *s = (void *)(uintptr_t)&x;     /* a static object in a block too */
}
