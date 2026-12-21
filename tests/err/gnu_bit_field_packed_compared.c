/* options: -std=gnu11 --target=x86_64-linux */
/* expect: static assertion failed: "packed bit-field" */
/* Under #pragma pack a bit-field never moves to a unit of its type: b goes at bit 5, and the struct is 5 bytes. */
#pragma pack(1)
struct S { int a : 5; int b : 30; };
#pragma pack()
_Static_assert(sizeof (struct S) == 8, "packed bit-field");
