/* options: -std=gnu11 --target=aarch64-linux */
/* expect: static assertion failed: "unnamed" */
/* On aarch64 an unnamed bit-field's type aligns its struct, as it doesn't on x86: 4, not 1. */
struct S { char c; int : 4; };
_Static_assert(_Alignof (struct S) == 1, "unnamed");
