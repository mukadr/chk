/* options: -std=gnu11 */
/* expect: 'a' can't be variably modified at file scope */
/* Not in an array size, which GCC makes variable then. */
int a[(unsigned long)(void *)4];
