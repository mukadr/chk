/* options: -std=gnu11 */
/* expect: static assertion failed: "member" */
/* __alignof__ of a member is the one it has in its struct: 1 under #pragma pack(1), not an int's 4. */
#pragma pack(1)
struct P1 { char c; int i; } p1;
#pragma pack()
_Static_assert(__alignof__ (p1.i) == 4, "member");
