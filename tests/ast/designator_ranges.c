/* options: -std=gnu11 */
/* GNU C's designator range [a ... b] gives each element from a to b the value; the list goes on after b, and b counts toward an array's size. */
int a[] = { [0 ... 3] = 1, 2 };         /* 0 to 3, then 4: five elements */
int b[8] = { [2 ... 5] = 7 };
int c[] = { [1 ... 1] = 9 };            /* one element in the range */
struct P { int x, y; } ps[] = { [0 ... 2].x = 1, [0 ... 2].y = 2 };
char d[] = { [0 ... 255] = 0, [ 'a' ... 'z' ] = 1 };
_Static_assert(sizeof a == 5 * sizeof (int), "five");
