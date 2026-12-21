/* options: -std=gnu11 */
/* With GNU C's gnu_inline, inline has GNU C's older meaning, as GCC has it: an inline definition is an external one, which may refer to what has internal linkage and define a static object, and an inline declaration needs no definition in the file. The kernel defines inline as inline __attribute__((__gnu_inline__)). */
#define inline inline __attribute__((__gnu_inline__))
static unsigned long task_size_max;
inline int decode_bug(unsigned long addr)
{
    static int calls;
    calls++;
    return addr < task_size_max;
}
inline int declared_only(void);
__attribute__((gnu_inline)) inline int attribute_first(void) { return (int)task_size_max; }
