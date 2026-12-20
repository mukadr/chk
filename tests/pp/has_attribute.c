/* options: -std=gnu11 */
/* GNU C's __has_attribute answers as GCC 16 does: 1 for a GNU attribute, C23's version for a standard one, 0 for one GCC doesn't know. */
#define PACKED packed
#if __has_attribute(packed) && __has_attribute(__packed__) && __has_attribute(PACKED)
spellings_and_macros_agree
#endif
#ifdef __has_attribute
it_is_a_macro_name
#endif
__has_attribute(fallthrough) __has_attribute(gnu::fallthrough) __has_attribute(gnu::nodiscard)
__has_attribute(__gnu__::aligned) __has_attribute(clang::aligned) __has_attribute(overloadable)
__has_attribute(const) __has_attribute(__counted_by__)
