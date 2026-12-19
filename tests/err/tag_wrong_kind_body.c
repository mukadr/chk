/* expect: tag 'T' is declared as 'struct' on line 2, not 'union' */
struct T;
union T { int x; };             /* same scope: this is T again, not a new tag */
