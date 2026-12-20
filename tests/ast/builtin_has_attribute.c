/* options: -std=gnu11 */
/* GNU C's __builtin_has_attribute is 1 where chk finds the attribute on what is named, written plain or between __; where it doesn't, the attribute may come through a typedef chk doesn't keep, so the value waits, as a sizeof's of a struct does; so does one asked with arguments, which GCC compares in its own way. */
char buf[4] __attribute__((nonstring));
int w __attribute__((unused));
int w;                                  /* the earlier declaration counts too */
struct S { char id[4] __attribute__((__nonstring__)); } s, *sp;
struct __attribute__((packed)) P { int a; };
int v __attribute__((aligned(16)));
void init(void) __attribute__((constructor));
enum {
    BUF = __builtin_has_attribute(buf, nonstring),          /* 1 */
    BUF2 = __builtin_has_attribute(buf, __nonstring__),     /* 1 */
    W = __builtin_has_attribute(w, unused),                 /* 1 */
    MEMBER = __builtin_has_attribute(s.id, nonstring),      /* 1 */
    ARROW = __builtin_has_attribute(sp->id, nonstring),     /* 1 */
    TAG = __builtin_has_attribute(struct P, packed),        /* 1 */
    NOT = __builtin_has_attribute(w, nonstring),            /* waits */
    CONST = __builtin_has_attribute(init, const),           /* a whole name, not a part of constructor: waits */
    ARGS = __builtin_has_attribute(v, aligned(16))          /* waits */
};
_Static_assert(__builtin_has_attribute(buf, nonstring), "a string that needn't end in 0");
