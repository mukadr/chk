/* expect: tag 'T' is declared as 'struct' on line 2, not 'union' */
struct T;
union T *u;                     /* T is a struct: union T means it too */
