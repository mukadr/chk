/* _Pragma("...") does what #pragma does, but a macro can make it. chk ignores it. */
_Pragma("once") int a;          /* the next token takes its place at the start of the line */
int b; _Pragma ( "GCC diagnostic push" )
#define DO_PRAGMA(x) _Pragma(#x)
DO_PRAGMA(pack(push, 1)) int c; /* the usual use: # makes the string */
#define FAST _Pragma("STDC FP_CONTRACT ON")
int d = 1 FAST + 2;             /* from a macro, anywhere in a line */
