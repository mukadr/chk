/* expect: 's' has internal linkage here, but external linkage on line 4 */
void f(void)
{
    extern int s;               /* external: no s is in scope */
}

static int s;                   /* internal: one name can't have both */
