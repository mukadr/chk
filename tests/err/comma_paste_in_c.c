/* expect: pasting ',' and '2' doesn't make a valid token */
/* In C, ', ## __VA_ARGS__' is an ordinary '##', and ',' and '2' are no one token (C99 6.10.3.3p3). GCC treats it as GNU C does in every mode; chk only in GNU C. */
#define H(fmt, ...) h(fmt, ## __VA_ARGS__)
H(1, 2)
