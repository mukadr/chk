/* options: -std=gnu11 */
/* An array is in its elements' address space: a pointer to a per-cpu array, as the kernel's cpumask_var_t is, goes to one to void in gs. */
struct cpumask { unsigned long bits[1]; };
typedef struct cpumask cpumask_var_t[1];
extern __seg_gs cpumask_var_t m;        /* the qualifier goes to the typedef's elements */
extern __seg_gs int arr[3][2];
void f(void)
{
    const void __seg_gs *p = (typeof((&(m)) + 0)) ((void *) 0);     /* the kernel's __verify_pcpu_ptr */
    const void __seg_gs *q = &arr;
    const void __seg_gs *r = arr[1];
    __seg_gs int (*a)[3][2] = &arr;                                 /* to an array in gs too */
}
