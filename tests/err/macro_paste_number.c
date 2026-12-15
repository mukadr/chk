/* expect: macro_paste_number.c:4:9: error: invalid suffix "x" on integer constant */
/* the bad constant is in no file, so the error is where the macro was used */
#define CAT(a, b) a ## b
int x = CAT(1, x);
