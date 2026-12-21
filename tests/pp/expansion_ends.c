/*
 * An expansion's tokens are freed once it is read to its end, and a call's
 * arguments once its expansion is made: each case here reads on past such an
 * end, from copies.
 */
#define f(x, y) [x y]
#define g f(1,
g 2)                            /* the arguments run on past the end of g */
#define h f
h(3, 4)                         /* f at the end of h, its '(' in the file */
#define twice(x) x x #x
twice(a + b)                    /* an argument used twice, and as written */
#define first(x, y) x
first(used, never(1))           /* an argument never used, nor expanded */
#define nothing
[nothing]                       /* an expansion of no tokens */
#define call(m, x) m(x)
call(twice, f(p, q))                /* an argument that is itself a call */
#define obj g 5 6) g 7 8)
obj                             /* two calls made from one expansion */
