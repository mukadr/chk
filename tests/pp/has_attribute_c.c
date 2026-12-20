/* In C, chk is no GCC: __has_attribute is an ordinary name. */
#ifdef __has_attribute
it_is_a_macro_name
#else
it_is_no_macro
#endif
__has_attribute(packed)
