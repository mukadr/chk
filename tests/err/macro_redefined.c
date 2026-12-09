/* expect: macro 'SUM' redefined differently */
/* a redefinition must have the same tokens, with space between the same ones */
#define SUM a + b
#define SUM a+b
