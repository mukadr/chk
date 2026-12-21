/* options: -std=gnu11 */
/* In GNU C an array is as qualified as its elements, as GCC has it and as C23 does: so a char (*)[32] converts to a const char (*)[32], adding a const, and the two may be compared and subtracted. The kernel passes its phy_interface_names so. ?: points to an array with the qualifiers of both. */
char names[4][32];
const char fixed[4][32];
struct strset_info { const char (*strings)[32]; };
int count(const char (*strings)[32]);
struct strset_info info = { names };
int c;
long f(void)
{
    count(names);
    if (names == fixed || names < fixed)
        return fixed - names;
    return sizeof (c ? names : fixed);
}
