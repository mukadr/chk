/* expect: invalid combination of type specifiers */
/* a qualifier after a typedef name doesn't make room for a specifier */
typedef int T;
T const unsigned x;
