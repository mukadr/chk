/* options: -std=gnu11 */
/* expect: the initialization of 'p' mixes pointers to different address spaces */
/* Nor does one to an array in the generic address space go to one in gs. */
int arr[3];
void f(void)
{
    const void __seg_gs *p = &arr;
}
