/* options: -std=gnu11 --target=i386-linux */
/* The alignments of the basic types, arrays and enums, and their sizes, as GCC gives them on i386-linux: _Alignof gives the one a struct's member gets, and __alignof__ GCC's preferred one, which differs on i386 alone. An enum is its integer type's, and an array its elements'. */
enum small { SMALL };
enum big { BIG = 1ULL << 40 };
double d;
struct S { double m; } s;
_Static_assert(_Alignof(char) == 1 && __alignof__(char) == 1, "char");
_Static_assert(_Alignof(short) == 2 && __alignof__(short) == 2, "short");
_Static_assert(_Alignof(int) == 4 && __alignof__(int) == 4, "int");
_Static_assert(_Alignof(long) == 4 && __alignof__(long) == 4, "long");
_Static_assert(_Alignof(long long) == 4 && __alignof__(long long) == 8, "long long");
_Static_assert(_Alignof(float) == 4 && __alignof__(float) == 4, "float");
_Static_assert(_Alignof(double) == 4 && __alignof__(double) == 8, "double");
_Static_assert(_Alignof(long double) == 4 && __alignof__(long double) == 4, "long double");
_Static_assert(_Alignof(_Complex float) == 4 && __alignof__(_Complex float) == 4, "_Complex float");
_Static_assert(_Alignof(_Complex double) == 4 && __alignof__(_Complex double) == 8, "_Complex double");
_Static_assert(_Alignof(_Complex long double) == 4 && __alignof__(_Complex long double) == 4, "_Complex long double");
_Static_assert(_Alignof(void *) == 4 && __alignof__(void *) == 4, "void *");
_Static_assert(_Alignof(_Bool) == 1 && __alignof__(_Bool) == 1, "_Bool");
_Static_assert(_Alignof(double[3]) == 4 && __alignof__(double[3]) == 8, "double[3]");
_Static_assert(_Alignof(__builtin_va_list) == 4 && __alignof__(__builtin_va_list) == 4, "__builtin_va_list");
_Static_assert(_Alignof(enum small) == 4 && __alignof__(enum small) == 4, "enum small");
_Static_assert(_Alignof(enum big) == 4 && __alignof__(enum big) == 8, "enum big");
_Static_assert(_Alignof(_Float128) == 16 && __alignof__(_Float128) == 16, "_Float128");
_Static_assert(sizeof(enum small) == 4, "enum small");
_Static_assert(sizeof(enum big) == 8, "enum big");
_Static_assert(sizeof(enum big[3]) == 24, "enum big[3]");
_Static_assert(__alignof__(d) == 8 && __alignof__(s.m) == 4 && __alignof__(d + 1) == 8, "expressions");
_Static_assert(__alignof__(void) == 1 && __alignof__(int (void)) == 1, "void and functions");
