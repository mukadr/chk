/* options: -std=gnu11 */
/* expect: the assignment mixes pointers to different types */
/* Only the type pointed to may differ in signedness, not one further in. */
int **ppi;
unsigned **ppu;
void f(void) { ppi = ppu; }
