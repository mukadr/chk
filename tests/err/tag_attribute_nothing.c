/* options: -std=gnu11 */
/* expect: expected identifier or '{', found ';' */
/* Attributes are no tag: an untagged struct needs its body still. */
struct __attribute__((packed));
