/* options: -std=gnu11 */
/* GNU C: gnu_inline counts on an inline declaration, and the inline declarations of a name agree on it; a declaration that isn't inline doesn't count either way. */
int declared_first(void);
inline int declared_first(void) __attribute__((gnu_inline));   /* a plain declaration before, without it */

inline int declared_then(void) __attribute__((gnu_inline));
int declared_then(void);                                        /* and one after */

extern inline int only_extern(void) __attribute__((gnu_inline));     /* never defined: gnu_inline lets it be */

static inline int both(void) __attribute__((gnu_inline));
static inline __attribute__((gnu_inline)) int both(void) { return 0; }    /* written before the type, the same */

static int counter;
int external(void) __attribute__((gnu_inline));     /* ignored: not inline */
inline int external(void) { return counter; }       /* an external definition all the same, after a plain declaration */

int main(void)
{
    return both() + external();
}
