/* expect: invalid combination of type specifiers */
/* a typedef name is a whole type, so nothing may be added to it */
typedef int T;
T unsigned x;
