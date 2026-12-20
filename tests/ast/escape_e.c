/* options: -std=gnu11 */
/* GNU C's \e and \E are the escape character, 27, in a character constant and in a string. */
_Static_assert('\e' == 27 && '\E' == 27, "escape");
char s[] = "\e[0m";                     /* four characters, then the null */
_Static_assert(sizeof s == 5, "one character");
#define ESC '\e'                        /* in a macro, read by the preprocessor's scanner too */
int esc = ESC;
