/* options: -std=gnu11 */
/* expect: label 'out' is not defined in this function */
/* Past its block's end, a local label is out of scope. */
void f(void)
{
    { __label__ out; out: ; }
    goto out;
}
