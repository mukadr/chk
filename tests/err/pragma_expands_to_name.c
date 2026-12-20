/* options: -std=gnu11 */
/* expect: expected a string literal in '_Pragma', found 'x' */
/* Expanded, it must still be a string. */
#define NAME x
_Pragma(NAME)
