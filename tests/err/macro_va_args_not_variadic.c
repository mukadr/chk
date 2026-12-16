/* expect: '__VA_ARGS__' can only be used in the body of a variadic macro */
#define F(a) a __VA_ARGS__
