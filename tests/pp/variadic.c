/* A '...' takes the rest of the arguments, commas included; __VA_ARGS__ stands for them in the body. */
#define CALL(f, ...) f(__VA_ARGS__)
#define ALL(...) [__VA_ARGS__]
#define STR(...) #__VA_ARGS__
#define CAT(a, ...) a ## __VA_ARGS__
#define ONE 1
int a = CALL(g, 1, 2, 3);
int b = CALL(g, (1, 2), 3);     /* the comma inside parentheses is no different here */
int c = CALL(g, );              /* the rest may be empty, but its comma must be there */
int d = ALL();                  /* with no other parameter, not even a comma */
int e = ALL(ONE, ALL(ONE));     /* expanded before it goes in, like any argument */
char *s = STR(ONE, "x",  y);    /* one string of them all, as written: not expanded */
int h = CAT(x, 1, 2);           /* only the first token of the rest is pasted */
#define FIRST(a, ...) a
#define REST(a, ...) __VA_ARGS__
int i = FIRST(REST(1, 2, 3), 4);    /* the commas REST makes don't split FIRST's arguments */
#define PASS(...) FIRST(__VA_ARGS__)
int j = PASS(5, 6);             /* but on the rescan they do split: FIRST gets 5 and 6 */
#define CALL(f, ...) f(__VA_ARGS__)
