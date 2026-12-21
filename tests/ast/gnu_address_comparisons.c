/* options: -std=gnu11 */
/* In GNU C a comparison of two pointers made of integer constants is folded, as an unsigned comparison of the addresses, as GCC has it: the kernel's trace events say whether a field's type is signed with (T) -1 < (T) 1, a pointer type too. */
#define is_signed_type(type) (((type)(-1)) < (type)1)
struct fpu;
struct trace_event_fields { const char *name; int is_signed; };
static struct trace_event_fields fields[] = { { "fpu", is_signed_type(struct fpu *) } };
enum {
    SIGNED_POINTER = is_signed_type(int *),         /* 0: the address -1 is the highest */
    SIGNED_INT = is_signed_type(int),               /* 1 */
    EQUAL = (int *)0 == (void *)0,                  /* 1 */
    NULL_CONSTANT = (int *)4 != 0,                  /* 1: 0 is a null pointer */
    THROUGH = (char *)(int *)8 >= (char *)8,        /* 1: a cast of a pointer keeps its address */
    LESS = (int *)4 <= (int *)3,                    /* 0 */
    SAME = (int *)3 <= (int *)3                     /* 1 */
};
