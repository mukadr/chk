/* options: -std=gnu11 */
/* expect: the initialization of 'p' mixes pointers to different address spaces */
/* A pointer to an array in gs doesn't go to one in the generic address space. */
extern __seg_gs int arr[3];
void f(void)
{
    const void *p = &arr;
}
