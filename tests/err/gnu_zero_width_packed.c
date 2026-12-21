/* options: -std=gnu11 --target=x86_64-linux */
/* expect: static assertion failed: "zero width" */
/* A zero-width bit-field moves the next member to its type's alignment even under #pragma pack(1): d is at 4, the struct 5 bytes. */
#pragma pack(1)
struct S { char c; int : 0; char d; };
#pragma pack()
_Static_assert(sizeof (struct S) == 2, "zero width");
