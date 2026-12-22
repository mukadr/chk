/* expect: a macro name must be an identifier, not '1' */
/* expect: '##' can't be at either end of a macro body */
/* expect: macro 'TWICE' redefined differently */
/* expect: expected an expression at the end of '#if' */
/* expect: extra tokens after '#else' */
/* expect: division by zero in '#elif' */
/* expect: invalid preprocessing directive '#frobnicate' */
/* expect: '#endif' without '#if' */
/* expect: #error of our own */
/* expect: macro 'TWICE' takes 1 argument, but 2 were given */
/* expect: a second '#else' for the same '#if' */
/* chk goes on after a directive with an error: what is wrong with one says nothing about the next */
#define 1 don't scan "this
#define PASTE(x) x ##
#define TWICE(x) ((x) + (x))
#define TWICE(x) (2 * (x))
/* an #if with an error is false, so its #else is kept, and the two don't clash */
#if 1 +
int a, a_too, 5;
#else junk
int a;
#endif
/* so is an #elif */
#if 0
#elif 1 / 0
5
#endif
#frobnicate /* a comment on the line
that ends on another */ is skipped
#endif
#error of our own
/* a call with the wrong arguments is only a name to the parser, which has nothing to say about it */
int f(void) { int TWICE = 1; return TWICE(1, 2); }
#if 1
int b;
#else
5
#else
5
#endif
