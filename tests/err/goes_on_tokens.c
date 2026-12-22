/* options: -std=gnu99 */
/* expect: invalid digit '8' in octal constant */
/* expect: hex constant has no digits */
/* expect: exponent has no digits */
/* expect: invalid suffix "abc" on integer constant */
/* expect: invalid digit '2' in binary constant */
/* expect: unknown escape sequence: '\q' */
/* expect: \x used with no following hex digits */
/* expect: empty character constant */
/* expect: missing terminating " character */
/* a bad token is still a token of its kind, so the parser goes on, and each has one error of its own */
int a = 0889;
int b = 0x;
double c = 1e+;
int d = 123abc;
int e = 0b1222;
char f[] = "\q" "a \" b";
char g = '\xg';
char h = '';
char i[] = "it has no end;
