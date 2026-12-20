/* options: -std=gnu11 */
/* expect: expected ')' after '...', found ',' */
/* Like C99's '...', a named one is the last parameter. */
#define F(args..., fmt) f(fmt, args)
