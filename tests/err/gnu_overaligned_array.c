/* options: -std=gnu11 --target=i386-linux */
/* expect: 'b' is an array whose elements are aligned to more than their size, which GCC doesn't allow */
/* No element after the first could be aligned to 8 if each is 1 byte. */
typedef char c8 __attribute__((aligned(8)));
c8 b[2];
