/* options: -std=gnu11 */
/* GNU C's _Float32, _Float64, _Float32x, _Float64x and _Float128, which glibc's headers use when chk claims to be GCC: each a type of its own, with its format's size, and the usual arithmetic conversions order them by format, then a _FloatN above a standard type above a _FloatNx, as GCC has it. */
_Float32 a; _Float64 b; _Float32x c; _Float64x d; _Float128 e;
float f; double g; long double h; int i;
_Static_assert(!__builtin_types_compatible_p(_Float32, float), "a type of its own");
_Static_assert(!__builtin_types_compatible_p(_Float64, _Float32x), "of the same format too");
int same = _Generic(f + a, _Float32: 1);        /* _FloatN above float */
int nx = _Generic(g + c, double: 1);            /* double above _Float32x */
int n = _Generic(b + c, _Float64: 1);
int wider = _Generic(h + e, _Float128: 1);      /* more precision than x86's long double */
int ld = _Generic(h + d, long double: 1);
int mixed = _Generic(a + g, double: 1);         /* by format first */
int integer = _Generic(a + i, _Float32: 1);
int less(void) { return a < f; }                /* real types, which < compares */
extern _Float128 strtof128(const char *restrict s, char **restrict end);   /* as glibc declares it */
const _Float64 *p;
