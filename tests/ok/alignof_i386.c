/* options: --target=i386-linux */
/* In C, _Alignof gives the alignment a struct's member gets (C11 6.5.3.4): on i386 a long long or a double is aligned to 4, and an enum as its integer type is. */
enum E { A };
_Static_assert(_Alignof(long long) == 4 && _Alignof(double) == 4 && _Alignof(double [2]) == 4, "i386");
_Static_assert(_Alignof(enum E) == 4 && sizeof (enum E) == 4, "enum");
