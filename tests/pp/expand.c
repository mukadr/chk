/* An object-like macro's name is replaced by its body, which is read again for more macros. */
#define ONE 1
#define TWO ONE + ONE       /* a macro inside a macro */
#define EMPTY
#define x x + 1             /* not expanded again inside itself: this ends */
#define a b
#define b a                 /* nor inside what it led to: a gives b gives a, and stops */
int i = TWO;
int j = (ONE);
EMPTY int k;                /* an empty macro: k keeps the start of the line */
int l = x;
int m = a, n = b;
#undef ONE
int o = ONE;                /* forgotten: no longer replaced */
char *s = "ONE";            /* nor in a string */
int ONEs;                   /* nor inside a longer name */
