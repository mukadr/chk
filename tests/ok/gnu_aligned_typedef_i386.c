/* options: -std=gnu11 --target=i386-linux */
/* In GNU C aligned on a typedef applies to every use of its name, as GCC has it: the kernel's __aligned_u64 is 8-aligned on i386, where a long long is 4-aligned in a struct. It sets _Alignof and __alignof__ both, may lower the alignment too, and leaves the size alone; aligned alone is the biggest, 16, and a typedef of the typedef keeps it. */
typedef unsigned long long au64 __attribute__((aligned(8)));
typedef int i2 __attribute__((aligned(2)));
typedef char c8 __attribute__((aligned(8)));
typedef double d4 __attribute__((aligned(4)));
typedef int ibig __attribute__((aligned));
typedef int isz __attribute__((aligned(sizeof(long))));
typedef au64 again;
typedef au64 lowered __attribute__((aligned(2)));
typedef au64 other __attribute__((unused));
typedef const au64 cau64;
au64 x; struct S { char c; au64 v; } s;
_Static_assert(_Alignof(au64) == 8 && __alignof__(au64) == 8 && sizeof(au64) == 8, "au64");
_Static_assert(_Alignof(i2) == 2 && __alignof__(i2) == 2 && sizeof(i2) == 4, "i2");
_Static_assert(_Alignof(c8) == 8 && sizeof(c8) == 1, "c8");
_Static_assert(_Alignof(d4) == 4 && __alignof__(d4) == 4, "d4");
_Static_assert(_Alignof(ibig) == 16, "ibig");
_Static_assert(_Alignof(again) == 8 && _Alignof(lowered) == 2 && _Alignof(other) == 8 && _Alignof(cau64) == 8, "chains");
_Static_assert(_Alignof(au64[2]) == 8 && __alignof__(x) == 8 && __alignof__(s.v) == 8, "uses");
