/* options: -std=gnu11 */
/* packed beats an aligned typedef, as the kernel's packed structs of __aligned_u64 have it; a struct inside a packed one keeps its own layout, and only its place is packed; a packed struct inside another is 1-aligned there. These are GCC's numbers, the same on every target chk knows. */
typedef unsigned long long au64 __attribute__((aligned(8)));
typedef int i2 __attribute__((aligned(2)));
struct A { char c; au64 v; } __attribute__((packed));
struct B { char c; au64 v __attribute__((packed)); };
struct C { char c; i2 v; } __attribute__((packed));
struct D { char c; struct { char d; int e; } in; } __attribute__((packed));
struct E { char c; struct F { char d; int e; } __attribute__((packed)) f; int g; };
_Static_assert(sizeof (struct A) == 9 && _Alignof (struct A) == 1 && __builtin_offsetof (struct A, v) == 1, "A");
_Static_assert(sizeof (struct B) == 9 && _Alignof (struct B) == 1 && __builtin_offsetof (struct B, v) == 1, "B");
_Static_assert(sizeof (struct C) == 5 && _Alignof (struct C) == 1, "C");
_Static_assert(sizeof (struct D) == 9 && __builtin_offsetof (struct D, in) == 1 && __builtin_offsetof (struct D, in.e) == 5, "D");
_Static_assert(sizeof (struct E) == 12 && _Alignof (struct E) == 4 && __builtin_offsetof (struct E, g) == 8, "E");
/* GCC ignores packed on a declaration of a tag that has no body, and on a typedef, as it warns: these are laid out as if it weren't there. */
struct __attribute__((packed)) G;
struct G { char c; int i; };
typedef struct E PE __attribute__((packed));
typedef int pint __attribute__((packed));
struct H { char c; pint i; };
_Static_assert(sizeof (struct G) == 8 && sizeof (PE) == 12 && sizeof (struct H) == 8, "ignored");
