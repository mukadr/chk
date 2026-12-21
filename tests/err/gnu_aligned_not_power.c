/* options: -std=gnu11 --target=i386-linux */
/* expect: the alignment of 'aligned' must be a power of 2, at most 2^28 */
/* An alignment is a power of 2. */
typedef int i3 __attribute__((aligned(3)));
