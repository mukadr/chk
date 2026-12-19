/* expect: 'x' has external linkage here, but internal linkage on line 3 */
static int x;
extern int x;                   /* internal, as the declaration before it */
int x;                          /* external: it disagrees with both */
