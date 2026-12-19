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

void k(void)
{
    extern int later;           /* no later in scope yet: external, and the same object as below */
    int twice(int);             /* nor any twice: the twice defined below */
}

int later;

int twice(int a)
{
    return 2 * a;
}

static int s;

void m(void)
{
    extern int s;               /* the file's static s: internal, so it agrees with it */
}

void h(void)
{
    static long x;              /* static in a block has no linkage: a new x */
    double hidden;
    {
        extern int x;           /* the long x in scope has no linkage: this means the file's x */
    }
}
