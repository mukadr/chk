/*
 * The three flags each token carries, one bit each: whether space comes
 * before it, whether it starts a line, and whether it is a macro's name that
 * must never be expanded again. Each is copied as tokens move through macros.
 */
#define fn(x) <x>
#define obj (x) <x>
fn(1) obj                       /* fn( is a function-like macro, obj ( is not */
#define empty
empty fn(2)                     /* an empty expansion hands its space on */
#define self self + 1
#define pass(x) x
pass(self)                      /* self stays unexpanded, through an argument too */
#define again(x) pass(x) x
again(self)
#define join(a, b) a ## b
join(fn, )(3) join(, fn)(4)     /* a name made by ## takes its side's flags */
#define bracket(a, b) [a ## b]
bracket(c, d)                   /* no space after the [, as none was before a */
