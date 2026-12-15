/* expect: macro_paste_invalid.c:4:9: error: pasting '+' and '-' doesn't make a valid token */
/* it makes two, '+' and '-' */
#define CAT(a, b) a ## b
int x = CAT(+, -) 1;
