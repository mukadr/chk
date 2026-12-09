/* A function-like macro's name followed by '(' is a call: each parameter in the body is replaced by its argument. */
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#define ID(x) x
#define NONE() 0
#define PAIR(x, y) x y
int m = MAX(1, 2);
int n = MAX((1, 2), 3);         /* a comma inside parentheses doesn't split arguments */
int o = ID(ID(4));              /* a call inside an argument */
int p = NONE();                 /* no parameters */
int q = PAIR(, 5);              /* an empty argument */
int r = MAX(1,
            2);                 /* a call over two lines */
int ID = 6;                     /* without a '(' the name is left alone */
int s = ID
    (7);                        /* the '(' may be on the next line */
#define ONE 1
int t = ID(ONE);                /* an argument is expanded before it goes in */
#define f(a) a + f(a)           /* not expanded again inside itself */
int u = f(2);
#define x 2 * x
int v = ID(x);                  /* x stays unexpanded for good: not 2 * 2 * x */
#define CALL(fn) fn(8)
int w = CALL(ID);               /* the body's rescan makes ID a call */
#define SP(a) [a]
int z = SP( 9 );                /* an argument takes its parameter's spacing */
