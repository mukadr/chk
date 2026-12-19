/* expect: a bit-field's width, 40, is more than the 32 bits of 'long' */
/* options: --target=i386-linux */
struct S { long l : 40; };      /* a long has 32 bits here */
