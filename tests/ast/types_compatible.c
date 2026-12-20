/* options: -std=gnu11 */
/* __builtin_types_compatible_p(a, b) is an int constant: 1 if the types are compatible, their top qualifiers aside, else 0. An enum is compatible with its integer type, and int [] with int [5]. Each assert fails if chk answers wrongly. */
enum E { A }; enum F { B };
struct S { int x; };
#define T(a, b) _Static_assert(__builtin_types_compatible_p(a, b) == 1, #a " vs " #b); 
#define N(a, b) _Static_assert(__builtin_types_compatible_p(a, b) == 0, #a " vs " #b); 
T(int, int)
T(const int, int)
T(int, volatile int)
N(const int *, int *)
T(int [], int [5])
N(int [4], int [5])
N(int, long)
N(long, long long)
N(char, signed char)
N(char, unsigned char)
T(unsigned, unsigned int)
T(enum E, unsigned int)
N(enum E, int)
N(enum E, enum F)
T(struct S, struct S)
T(int (*)(), int (*)(int))
N(int *, void *)
T(typeof(1 + 1), int)
int z[__builtin_types_compatible_p(int, int) + 1];
static int q = __builtin_types_compatible_p(char *, char *);
