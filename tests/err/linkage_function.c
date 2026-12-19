/* expect: 'f' has internal linkage here, but external linkage on line 2 */
int f(void);
static int f(void)              /* static may only come first */
{
    return 0;
}
