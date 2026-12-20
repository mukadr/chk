/* expect: unexpected character '@' */
/* A character that is no token of C reaches the parser through a macro, which reports it where the macro was used. */
#define AT @
int x = AT;
