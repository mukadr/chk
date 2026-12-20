/* expect: a named '...', as in 'args...', is GNU C */
/* C names no '...': only GNU C lets the last parameter take the rest of the call. */
#define F(fmt, args...) f(fmt, args)
