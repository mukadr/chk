/* options: -std=gnu11 */
/* GNU C may name a macro's '...': the name, not __VA_ARGS__, then takes the rest of the call. */
#define F(fmt, args...) f(fmt, args)
#define G(args...) g(args)
#define S(args...) #args
F(1, 2, 3)
G()
G(a, (b, c), d)
S(a, b)
F(1, )
