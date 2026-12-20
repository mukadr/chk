/* options: -std=gnu11 */
/* expect: expected identifier, found '__attribute__' */
/* GCC takes no attributes before a later member's declarator. */
struct S { int x, __attribute__((packed)) y; };
