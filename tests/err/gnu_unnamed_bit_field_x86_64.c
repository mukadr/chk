/* options: -std=gnu11 --target=x86_64-linux */
/* expect: static assertion failed: "unnamed" */
/* On x86 an unnamed bit-field's type doesn't align its struct: 1, not an int's 4. */
struct S { char c; int : 4; };
_Static_assert(_Alignof (struct S) == 4, "unnamed");
