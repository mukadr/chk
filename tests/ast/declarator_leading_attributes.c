/* options: -std=gnu11 */
/* GNU C: attributes before a later declarator, after a comma, are its own, as in the kernel's int a, __maybe_unused b; they come before those after it. */
int a, __attribute__((unused)) b;       /* b's own */
int __attribute__((used)) c, __attribute__((unused)) d __attribute__((aligned(8)));     /* the declaration's, then d's two */
typedef int T, __attribute__((aligned(16))) U;
struct S {
    int x;
    int __attribute__((unused)) : 3;    /* the specifiers', on a bit-field with no name */
};
void f(void)
{
    int i, __attribute__((unused)) j;   /* in a block, as the kernel's */
}
