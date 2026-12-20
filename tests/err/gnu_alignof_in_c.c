/* expect: expected expression, found 'unsigned' */
/* In C, __alignof__ is a name, as chk takes GCC's keywords (see step 211). */
int a = __alignof__(unsigned);
