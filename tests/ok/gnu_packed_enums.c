/* options: -std=gnu11 */
/* A packed enum, as the kernel's __packed enums are, has the first integer type that holds its values, starting with char: unsigned if none is negative. Its enumerators stay ints, and its values promote to int. */
#define TYPE(x) _Generic((x), signed char: 1, unsigned char: 2, short: 3, unsigned short: 4, int: 5, unsigned: 6, \
    long: 7, unsigned long: 8, default: 0)
enum __attribute__((packed)) A { A0, A1 };
enum __attribute__((packed)) B { B0 = -1, B1 = 1 };
enum __attribute__((packed)) C { C0 = 300 };
enum __attribute__((packed)) D { D0 = -300 };
enum __attribute__((packed)) E { E0 = 70000 };
enum __attribute__((packed)) F { F0 = 0x100000000LL };
enum G { G0 = 255 } __attribute__((__packed__));        /* after the }, and between __ */
typedef enum { H0 = 128, H1 = -1 } __attribute__((packed)) H;
enum A a; enum B b; enum C c; enum D d; enum E e; enum F f; enum G g; H h;
_Static_assert(sizeof a == 1 && _Alignof(enum A) == 1 && TYPE(a) == 2 && TYPE(A0) == 5, "A");
_Static_assert(sizeof b == 1 && TYPE(b) == 1, "B");
_Static_assert(sizeof c == 2 && _Alignof(enum C) == 2 && TYPE(c) == 4, "C");
_Static_assert(sizeof d == 2 && TYPE(d) == 3, "D");
_Static_assert(sizeof e == 4 && TYPE(e) == 6, "E");
_Static_assert(sizeof f == 8 && TYPE(f) == 8, "F");
_Static_assert(sizeof g == 1 && TYPE(g) == 2, "G");
_Static_assert(sizeof h == 2 && TYPE(h) == 3, "H");
_Static_assert(TYPE(a + 0) == 5 && TYPE(+g) == 5, "promoted");
