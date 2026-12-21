/* options: -std=gnu11 */
/* expect: static assertion failed: "pack" */
/* Under #pragma pack(1) no member is aligned to more than 1: 1 + 4 + 8. */
#pragma pack(1)
struct P1 { char c; int i; double d; };
#pragma pack()
_Static_assert(sizeof (struct P1) == 16, "pack");
