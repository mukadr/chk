/* options: -std=gnu11 */
/* expect: '__VA_ARGS__' can only be used in the body of a variadic macro */
/* A named '...' is that name: __VA_ARGS__ is nothing in the body. */
#define F(fmt, args...) f(fmt, __VA_ARGS__)
