/* options: -std=gnu11 */
/* expect: the argument of '__builtin_isnan' must be a real floating number */
/* expect: the argument of '__builtin_signbit' must be a real floating number */
/* expect: the argument of '__builtin_isfinite' must be a real floating number */
/* expect: '__builtin_isnan' takes 1 argument, not 0 */
/* expect: '__builtin_isinf' takes 1 argument, not 2 */
/* expect: the value of enumerator 'E' must be an integer constant expression */
/* expect: the initialization of 'nan' is not a constant */
/* expect: static assertion failed: "clrsb" */
/* A test of a floating number takes one, of a real type: no integer is converted to one, as GCC has it. */
double x;
char *s;
int f(int *p, _Complex double z)
{
    return __builtin_isnan(1) + __builtin_signbit(p) + __builtin_isfinite(z) + __builtin_isnan() +
        __builtin_isinf(x, x);
}
enum { E = __builtin_isnan(x) };
double nan = __builtin_nan(s);
_Static_assert(__builtin_clrsb(1) == 31, "clrsb");
