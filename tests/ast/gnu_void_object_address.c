/* options: -std=gnu11 */
/* In GNU C & takes the address of an object of type void, as GCC has it: the kernel's linker symbols, such as extern const void __start_notes, are only addresses. */
extern const void __start_notes, __stop_notes;
extern void plain;
const void *notes = &__start_notes;
void *where = &plain;
unsigned size(void)
{
    return &__stop_notes - &__start_notes;      /* GNU C's arithmetic on void pointers */
}
