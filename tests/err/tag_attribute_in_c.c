/* expect: expected ';', found 'S' */
/* In C, __attribute__ is a name: the tag, followed by the declarator ((packed)). */
struct __attribute__((packed)) S { int i; };
