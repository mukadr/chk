/* options: -std=gnu11 */
/* GNU C: a declarator's own attributes come after it, before an initializer or a member's width; those of the specifiers come first. */
static int x __attribute__((aligned(8))) = 1, y __attribute__((unused)) __attribute__((used));
extern int remove(const char *p) __attribute__((__nothrow__, __leaf__));
__attribute__((cold)) void f(void) __attribute__((noreturn)), g(void);
typedef int T __attribute__((aligned(16))), U __attribute__((may_alias));
struct S {
    long a __attribute__((aligned(8)));
    int b : 3 __attribute__((packed));
};
static void drop(int *p);
void h(int a __attribute__((unused)), int (*cb)(int b __attribute__((unused))))
{
    int z __attribute__((cleanup(drop))) = 0;
}
