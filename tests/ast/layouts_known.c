/* options: -std=gnu11 --target=x86_64-linux */
/* Which layouts chk knows, shown as enumerators' values: a struct's, a union's, an array of them, and one with a bit-field; and packed ones; but not one with a bit-field whose width isn't known, as chk reads no floating constant, nor yet one with aligned on the struct or a member, nor one of a type that mode or vector_size changes, so that no size is wrong. */
typedef int si __attribute__((mode(SI)));
typedef int v4 __attribute__((vector_size(16)));
struct S { char c; int i; };
union U { char c; double d; };
struct B { int b : 3; };
struct L { int b : (int) 3.0; };
struct P { char c; int i; } __attribute__((packed));
struct M { char c; int i __attribute__((packed)); };
struct A { char c; int i __attribute__((aligned(8))); };
struct D { char c; si i; };
struct W { char c; } __attribute__((aligned(16)));
enum {
    KNOWN_STRUCT = sizeof (struct S),
    KNOWN_UNION = sizeof (union U),
    KNOWN_ARRAY = sizeof (struct S [3]),
    BIT_FIELD = sizeof (struct B),
    WIDTH_NOT_KNOWN = sizeof (struct L),
    PACKED = sizeof (struct P),
    PACKED_MEMBER = sizeof (struct M),
    ALIGNED_MEMBER = sizeof (struct A),
    MODE = sizeof (struct D),
    MODE_TYPE = sizeof (si),
    MODE_ALIGNMENT = _Alignof (si),
    VECTOR = sizeof (v4),
    ALIGNED = sizeof (struct W)
};
