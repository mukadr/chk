/* options: --target=x86_64-linux */
/* A long has 64 bits here, so a bit-field of one may have 40. */
struct S { long l : 40; };
