/* expect: '__VA_ARGS__' can only be used in the body of a variadic macro */
/* not even as the name of a parameter */
#define F(__VA_ARGS__) 1
