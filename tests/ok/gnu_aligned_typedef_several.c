/* options: -std=gnu11 */
/* Of several aligned on a typedef, GCC takes the last, whether it raises or lowers; an attribute of another name, such as align, which GCC ignores, gives none. */
typedef int a __attribute__((aligned(8), aligned(4)));
typedef int b __attribute__((aligned(4))) __attribute__((aligned(16)));
typedef int e __attribute__((aligned(16))) __attribute__((aligned(2)));
_Static_assert(_Alignof(a) == 4 && _Alignof(b) == 16 && _Alignof(e) == 2, "the last");
