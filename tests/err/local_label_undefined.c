/* options: -std=gnu11 */
/* expect: label 'out' is declared with __label__ on line 6, but not defined in its block */
/* A local label must be defined in its block. */
void f(void)
{
    __label__ out;
    goto out;
    ;
}
