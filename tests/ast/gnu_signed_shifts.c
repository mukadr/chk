/* options: -std=gnu11 */
/* In GNU C a left shift of a signed value moves its bits, as GCC's manual has it: into the sign bit, out past it, and of a negative value; the kernel's flags are made so. */
enum {
    TOP = 1 << 31,          /* the least int */
    WRAP = 3 << 30,         /* 0xc0000000 as an int */
    GONE = 2 << 31,         /* 0: the bit is shifted out */
    NEG = -1 << 1           /* -2 */
};
long l = 1L << 63;          /* the least long */
