/* options: -std=gnu11 */
/* expect: label 'out' is declared with __label__ on line 6, but not defined in its block */
/* Its block's out, not the function's, is the one goto means. */
void f(void)
{
    { __label__ out; goto out; }
out:
    ;
}
