/* A block's extern, or a function declared in a block, means the declaration further out. */
int x;
static int hidden;
int f(int);

void g(void)
{
    extern int x;               /* the file's x */
    extern int hidden;          /* the file's hidden: internal, as static gave it */
    int f(int);                 /* a function in a block has linkage too */
    {
        extern int x;           /* the x of the block around it, which is the file's */
        long f;                 /* a local has no linkage: it may have any type */
    }
}

void h(void)
{
    static long x;              /* static in a block has no linkage: a new x */
    double hidden;
    {
        extern int x;           /* the long x in scope has no linkage: this means the file's x */
    }
}
