/* A function declared inline with external linkage is defined somewhere in the file; one of internal linkage, or declared in a block, needn't be. */
inline int later(void);                 /* defined below */
inline int later(void)
{
    return 1;
}
int plain(void)
{
    return 2;
}
inline int plain(void);                 /* inline after the definition: still defined */
static inline int unused(void);         /* internal linkage: not this rule */

void g(void)
{
    inline int elsewhere(void);         /* in a block: not this rule */
}
