/* extern, static, auto and register: a storage class is a specifier like the others. */
typedef int T;

extern int count;
static int hidden = 1, *ph = &hidden;   /* one storage class for every declarator */
int static late;            /* any position is valid, if obsolescent */
const static char *name;
static T t;                 /* with a typedef name */
T static u;
static int helper(void);
extern int (*handler)(int);
static struct S { int x; } s;           /* with a struct body: the struct node has none */

static int helper(void)     /* a function definition */
{
    return hidden;
}

int main(void)
{
    auto int a = 1;
    register int r;
    static int calls;
    extern int count;

    r = a;
    return r + calls + count + helper();
}
