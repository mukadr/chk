/* options: -std=gnu11 */
/* In GNU C, _Pragma's operand is macro-expanded first, as GCC does, so a macro can make its string, as the kernel's __diag does. */
#define STR1(x) #x
#define STR(x) STR1(x)
#define DIAG(s) _Pragma(STR(GCC diagnostic s))
DIAG(push)
int a;
_Pragma(STR(GCC diagnostic pop))
#define TEXT "GCC diagnostic push"
_Pragma(TEXT) int b;                    /* an object-like macro too */
