/* options: -std=gnu11 */
/* In GNU C, a struct with a flexible array member may be a member of another struct, anywhere, or an element of an array, as GCC has it: the kernel's struct pt_regs holds one. */
struct F { int n; int a[]; };
struct S { int x; struct F f; };        /* last */
struct T { struct F f; int x; };        /* or not */
struct U { int x; struct F f[2]; };     /* an array of them */
struct V { int x; union { struct F f; int y; }; };  /* through an anonymous union */
struct F arr[2];
unsigned long z = sizeof (struct F [3]);
