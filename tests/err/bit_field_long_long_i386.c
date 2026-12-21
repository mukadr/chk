/* options: --target=i386-linux */
/* expect: static assertion failed: "units" */
/* On i386 a long long is 4-aligned in a struct, so its bit-field may span the two 4-byte units a long long has, but not three: x moves from bit 8 to 32, and the struct is 12 bytes. */
struct S { char c; long long x : 60; };
_Static_assert(sizeof (struct S) == 8, "units");
