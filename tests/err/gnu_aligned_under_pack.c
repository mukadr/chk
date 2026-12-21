/* options: -std=gnu11 */
/* expect: static assertion failed: "pack" */
/* #pragma pack caps aligned too: i at 2, not 8. */
#pragma pack(push, 2)
struct S { char c; int i __attribute__((aligned(8))); };
#pragma pack(pop)
_Static_assert(__builtin_offsetof (struct S, i) == 8, "pack");
