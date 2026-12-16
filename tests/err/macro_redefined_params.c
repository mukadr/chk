/* expect: macro 'F' redefined differently */
/* the names of the parameters are part of the definition, even when the body uses none */
#define F(a) 1
#define F(b) 1
