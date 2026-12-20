/* An object of static storage duration takes constants: arithmetic constants and address constants. */
struct P { int x, y; } sp;
int g, a[4];
int f(void);
enum { E = 3 };

int i = E * 2 + sizeof g;               /* an enumerator, sizeof */
double d = 1.0 / 3 + (int) 2.5;         /* floating constants, and casts between arithmetic types */
int r = 1 ? 2 : g;                      /* an operand that isn't evaluated may be anything */
int o = 0 && g;
int *null = 0;
int *addr = &g;
int *elem = &a[E];                      /* an element by an integer constant */
int *decay = a + 1;                     /* an array is its address */
int *member = &sp.y;
int *arrow = &(&sp)->y;
int *fixed = (int *) 4 + 1;             /* an integer cast to a pointer */
int *offset = &((struct P *) 0)->y;
int (*fp)(void) = f;                    /* a function is its address, */
int (*fp2)(void) = &f;
int (*fp3)(void) = *f;                  /* even through * */
char *str = "abc" + 1;
int *literal = (int []) { 1, 2 };       /* at file scope, a compound literal lives as long as the program */
struct P ps[2] = { { 1, 2 }, { E, sizeof sp } };
void *cast = (void *) &sp;
_Bool b = &g;

void h(int n)
{
    static int x;
    static int *px = &x;                /* a static local has static storage duration */
    int local = n;                      /* an automatic object takes anything, */
    int list[2] = { n, local };         /* in a brace list too */
    struct P p = sp;
    extern int g;
    static int *pg = &g;

    (void) px;
    (void) list;
    (void) p;
    (void) pg;
}
