/* options: -std=gnu11 */
/* expect: static assertion failed: "under pack" */
/* Under #pragma pack a bit-field aligns its struct as its type would, capped by the pack, packed or not: 8, not 1. */
#pragma pack(push, 8)
struct S { long b : 28 __attribute__((packed)); };
#pragma pack(pop)
_Static_assert(_Alignof (struct S) == 1, "under pack");
