/* options: -std=gnu11 */
/* expect: static assertion failed: "tight" */
/* A packed bit-field never moves, not even to a byte: b at bit 6, c at 13, so the struct is 2 bytes, not 3. */
struct V { char a : 6; char b : 7; char c : 3; } __attribute__((packed));
_Static_assert(sizeof (struct V) == 3, "tight");
