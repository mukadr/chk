/* expect: can't #define '__LINE__': C predefines it */
/* __LINE__ is predefined too, though it isn't in the table of macros */
#define __LINE__ 0
