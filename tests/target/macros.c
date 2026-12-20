/*
 * The macros chk predefines for the default target, as the compiler that built it does: the runner
 * checks that chk -E prints what cc -E -P prints. Every macro a target in target.c may define, and a
 * few no target there defines, which cc must not define either.
 * Each line names the macro, as have_ and the name without its underscores, which no compiler
 * defines (in GNU mode, cc defines linux and unix), and then gives its value.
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
#ifdef __arm__
have_arm: __arm__
#endif
#ifdef __riscv
have_riscv: __riscv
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
#ifdef __APPLE__
have_APPLE: __APPLE__
#endif
#ifdef __MACH__
have_MACH: __MACH__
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

/* The floating limits, as GCC's <float.h> uses them in C99. */
flt_radix: __FLT_RADIX__
flt_eval_method: __FLT_EVAL_METHOD__
decimal_dig: __DECIMAL_DIG__
flt_mant_dig: __FLT_MANT_DIG__
flt_dig: __FLT_DIG__
flt_min_exp: __FLT_MIN_EXP__
flt_min_10_exp: __FLT_MIN_10_EXP__
flt_max_exp: __FLT_MAX_EXP__
flt_max_10_exp: __FLT_MAX_10_EXP__
flt_max: __FLT_MAX__
flt_epsilon: __FLT_EPSILON__
flt_min: __FLT_MIN__
dbl_mant_dig: __DBL_MANT_DIG__
dbl_dig: __DBL_DIG__
dbl_min_exp: __DBL_MIN_EXP__
dbl_min_10_exp: __DBL_MIN_10_EXP__
dbl_max_exp: __DBL_MAX_EXP__
dbl_max_10_exp: __DBL_MAX_10_EXP__
dbl_max: __DBL_MAX__
dbl_epsilon: __DBL_EPSILON__
dbl_min: __DBL_MIN__
ldbl_mant_dig: __LDBL_MANT_DIG__
ldbl_dig: __LDBL_DIG__
ldbl_min_exp: __LDBL_MIN_EXP__
ldbl_min_10_exp: __LDBL_MIN_10_EXP__
ldbl_max_exp: __LDBL_MAX_EXP__
ldbl_max_10_exp: __LDBL_MAX_10_EXP__
ldbl_max: __LDBL_MAX__
ldbl_epsilon: __LDBL_EPSILON__
ldbl_min: __LDBL_MIN__
sizeof_short: __SIZEOF_SHORT__
sizeof_int: __SIZEOF_INT__
sizeof_long: __SIZEOF_LONG__
sizeof_long_long: __SIZEOF_LONG_LONG__
sizeof_float: __SIZEOF_FLOAT__
sizeof_double: __SIZEOF_DOUBLE__
sizeof_long_double: __SIZEOF_LONG_DOUBLE__
sizeof_pointer: __SIZEOF_POINTER__
sizeof_size_t: __SIZEOF_SIZE_T__
sizeof_ptrdiff_t: __SIZEOF_PTRDIFF_T__
sizeof_wchar_t: __SIZEOF_WCHAR_T__
byte_order: __BYTE_ORDER__ __ORDER_LITTLE_ENDIAN__ __ORDER_BIG_ENDIAN__ __ORDER_PDP_ENDIAN__
#ifdef __FLOAT_WORD_ORDER__
have_FLOAT_WORD_ORDER: __FLOAT_WORD_ORDER__
#endif
