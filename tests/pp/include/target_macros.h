/*
 * Every macro that a target in target.c may predefine: a line for each one defined, naming it
 * as have_ and the name without its underscores, then giving its value.
 */
#ifdef __x86_64__
have_x86_64: __x86_64__
#endif
#ifdef __x86_64
have_x86_64: __x86_64
#endif
#ifdef __amd64__
have_amd64: __amd64__
#endif
#ifdef __amd64
have_amd64: __amd64
#endif
#ifdef __i386__
have_i386: __i386__
#endif
#ifdef __i386
have_i386: __i386
#endif
#ifdef __aarch64__
have_aarch64: __aarch64__
#endif
#ifdef __LP64__
have_LP64: __LP64__
#endif
#ifdef _LP64
have_LP64: _LP64
#endif
#ifdef __ILP32__
have_ILP32: __ILP32__
#endif
#ifdef _ILP32
have_ILP32: _ILP32
#endif
#ifdef __CHAR_UNSIGNED__
have_CHAR_UNSIGNED: __CHAR_UNSIGNED__
#endif
#ifdef __linux__
have_linux: __linux__
#endif
#ifdef __linux
have_linux: __linux
#endif
#ifdef __gnu_linux__
have_gnu_linux: __gnu_linux__
#endif
#ifdef __unix__
have_unix: __unix__
#endif
#ifdef __unix
have_unix: __unix
#endif
#ifdef __ELF__
have_ELF: __ELF__
#endif

/* The limits of the types, and the types of size_t, ptrdiff_t and wchar_t, as GCC's headers use them. */
char_bit: __CHAR_BIT__
schar_max: __SCHAR_MAX__
shrt_max: __SHRT_MAX__
int_max: __INT_MAX__
long_max: __LONG_MAX__
long_long_max: __LONG_LONG_MAX__
wchar_max: __WCHAR_MAX__
wchar_min: __WCHAR_MIN__
size_type: __SIZE_TYPE__
ptrdiff_type: __PTRDIFF_TYPE__
wchar_type: __WCHAR_TYPE__
