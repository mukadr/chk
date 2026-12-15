/* '##' joins the tokens on its two sides into one. */
#define CAT(a, b) a ## b
#define XCAT(a, b) CAT(a, b)
#define ONE 1
int CAT(foo, bar);
CAT(un, signed) u;                  /* the new token may be a keyword */
int a = CAT(1, 2) CAT(+, +);        /* or a number, or a punctuator */
int b = CAT(ON, E);                 /* or a macro's name, which is expanded */
int CAT(x, ONE);                    /* the arguments are not expanded: xONE */
int XCAT(x, ONE);                   /* unless they went through another macro first: x1 */
int c = CAT(1 + 2, 3 + 4);          /* only the tokens next to the '##' are joined */
int CAT(d, ), CAT(, e) CAT(, );     /* an empty argument leaves the other side alone */
#define AFTER(a, b) x a##b
AFTER(, y);                         /* and what is before it: x y, not xy */
#define CAT3(a, b, c) a ## b ## c
int CAT3(f, _, g), CAT3(h, , i);
#define BOTH(a) a a ## 2
int d = BOTH(ONE);                  /* the same parameter expanded and not */
#define NAME(x) #x ## x
char *e = NAME();                   /* '#' goes first: its string is the left side */
#define LONG lo ## ng
LONG f;                             /* object-like macros have '##' too */
#define HASHES # ## #
XCAT(HASHES, ) CAT(a ## b, c)       /* a '##' not written in the body joins nothing */
