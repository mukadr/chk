/* options: -std=gnu11 */
/* expect: has more items than the object takes */
/* The list goes on after its high end. */
int a[4] = { [1 ... 3] = 0, 5 };
