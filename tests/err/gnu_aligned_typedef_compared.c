/* options: -std=gnu11 --target=i386-linux */
/* expect: static assertion failed: "known" */
/* The alignment is known, and compared: 8, not a long long's 4 in a struct on i386. */
typedef unsigned long long au64 __attribute__((aligned(8)));
_Static_assert(_Alignof(au64) == 4, "known");
