/* An enum's integer type is unsigned int, or int if one of its values is negative, as GCC has it. */
enum U { U0, U1 = 5 } u;
enum N { N0 = -1, N1 } n;
struct P { int x; };
enum L { L0 = sizeof (struct P), L1 } l;   /* a value not known yet is taken as not negative */

int f(void)
{
    u + 0;                      /* unsigned int */
    n + 0;                      /* int */
    l + 0;                      /* unsigned int */
    -u;                         /* unsigned int */
    -n;                         /* int */
    return -1 < u;              /* -1 becomes unsigned: 0 */
}

unsigned int u;                 /* compatible with enum U */
int n;                          /* compatible with enum N */
