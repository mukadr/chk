/* options: -std=gnu11 */
/* In GNU C an operand of a constant that isn't evaluated may be anything, as GCC folds it away: the kernel's _IOC_TYPECHECK names a variable in the arm it doesn't take, in a case value. Not in an array size, though, which GCC makes variable then. */
extern unsigned int __invalid_size_argument_for_IOC;
#define _IOC_TYPECHECK(t) ((sizeof(t) == sizeof(t[1]) && sizeof(t) < (1 << 14)) ? sizeof(t) : __invalid_size_argument_for_IOC)
#define _IOR(type, nr, argtype) ((2U << 30) | ((type) << 8) | (nr) | (_IOC_TYPECHECK(argtype) << 16))
int g;
int f(void);
struct S { int a[3]; };
enum {
    TAKEN = 1 ? 4 : g,              /* 4 */
    OTHER = 0 ? f() : 5,            /* 5 */
    AND = 0 && f(),                 /* 0 */
    OR = 1 || g                     /* 1 */
};
struct B { int b : 1 ? 3 : g; };
_Static_assert(1 ? 1 : g, "");
_Static_assert(sizeof(struct S) == 12 || g, "");     /* the layout may make g unevaluated */
int ioctl(unsigned cmd)
{
    switch (cmd) {
    case _IOR('H', 0x10, int):
        return 1;
    case _IOR('H', 0x11, struct S):     /* which arm is taken waits for the struct's layout */
        return 2;
    }
    return 0;
}
