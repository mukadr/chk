/* expect: an array size must be greater than zero, not 0 */
int a[0 && 1 / 0];              /* 0: the division is never evaluated */
