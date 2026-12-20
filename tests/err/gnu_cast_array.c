/* options: -std=gnu11 */
/* expect: a cast must be to void or to a scalar type: a number or a pointer */
/* An array is cast to nothing, its own type neither. */
void f(void)
{
    int a[2];
    (int [2]) a;
}
