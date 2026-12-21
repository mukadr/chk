/* options: -std=gnu11 */
/* In GNU C a value of one of a union's members' types may be cast to the union, which then holds it, as GCC has it: the kernel's (union ibs_fetch_ctl)config. The operand is converted as a value is, so an array or a function stands for its address, and a const long is a long. Of constants, the cast is a constant. */
union ibs_fetch_ctl {
    unsigned long long val;
    struct { unsigned long long fetch_maxcnt : 16; } bits;
};
union U { long l; int *p; void (*fp)(void); };
int a[3];
void fn(void);
const long fixed = 2;
union U as_number = (union U)3L;
union U as_address = (union U)&a[1];
unsigned long long count(unsigned long long config)
{
    union ibs_fetch_ctl fetch_ctl = (union ibs_fetch_ctl)config;
    union U u;

    u = (union U)a;
    u = (union U)fn;
    u = (union U)fixed;
    return fetch_ctl.bits.fetch_maxcnt + u.l;
}
