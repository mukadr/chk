/* options: -std=gnu11 */
/* GNU C folds __builtin_strlen of a string literal: its characters before the first whose value is 0, all its pieces' joined. The kernel's MODULE_INFO checks a string has no NUL so. */
enum {
    PLAIN = __builtin_strlen("abc"),            /* 3 */
    JOINED = __builtin_strlen("ab" "cd"),       /* 4 */
    OCTAL = __builtin_strlen("a\0b"),           /* 1 */
    OCTAL_NOT = __builtin_strlen("a\08"),       /* 1: 8 is no octal digit, so \0 ends it */
    HEX = __builtin_strlen("ab" "\x00" "cd"),   /* 2: a later piece's NUL */
    NOT_ZERO = __builtin_strlen("\x10\0010"),   /* 3: neither escape is 0 */
    EMPTY = __builtin_strlen("")                /* 0 */
};
#define MODULE_INFO(tag, info) \
    _Static_assert(sizeof(info) - 1 == __builtin_strlen(info), "MODULE_INFO(" #tag ", ...) contains embedded NUL byte"); \
    static const char modinfo_##tag[] = #tag "=" info
MODULE_INFO(license, "GPL");
static const unsigned long len = __builtin_strlen("abc");     /* a constant initializer */
