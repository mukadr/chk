/* expect: pasting '/' and '*' doesn't make a valid token */
/* comments are gone before macros are expanded, so none can start here */
#define CAT(a, b) a ## b
int x = CAT(/, *) 1;
