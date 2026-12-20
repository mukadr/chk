/* options: -std=gnu11 */
/* expect: the index 4 is past the end of an array of 4 */
/* Its high end is an index of the array too. */
int a[4] = { [1 ... 4] = 0 };
