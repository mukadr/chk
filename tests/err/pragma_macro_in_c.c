/* expect: expected a string literal in '_Pragma', found 'TEXT' */
/* In C, _Pragma takes a string literal as written. */
#define TEXT "GCC diagnostic push"
_Pragma(TEXT)
