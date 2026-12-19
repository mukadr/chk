/* expect: tag 'T' is declared as 'union' on line 2, not 'enum' */
union T { int x; };
enum T e;
