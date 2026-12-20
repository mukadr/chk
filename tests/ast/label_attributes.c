/* options: -std=gnu11 */
/* GNU C: attributes after a label's ':' are the label's, as the kernel's failed: __maybe_unused has them; then its statement follows. */
void f(void);
void g(int c)
{
    if (c)
        goto out;
failed: __attribute__((unused))         /* never jumped to, so it is marked unused */
    f();
out: __attribute__((hot)) __attribute__((cold))
    ;                                   /* a null statement, as any other */
}
