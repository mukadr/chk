/* options: -std=gnu11 */
/* expect: the designator range [3 ... 1] is empty */
/* Its low end comes first. */
int a[4] = { [3 ... 1] = 0 };
