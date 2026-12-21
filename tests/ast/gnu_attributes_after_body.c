/* options: -std=gnu11 */
/* In GNU C attributes right after a body's '}' are the type's, as GCC has them, even where declarators follow: the kernel's struct S { ... } __packed;. Those after the declarator are the declarator's. */
struct A { char c; int i; } __attribute__((packed));
struct D { char c; int i; } __attribute__((packed)) d;
struct E { char c; } __attribute__((aligned(8))) e, f __attribute__((unused));
typedef struct { char c; int i; } __attribute__((packed)) F;
enum G { ONE } __attribute__((packed));
