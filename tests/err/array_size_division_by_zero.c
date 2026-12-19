/* expect: 'a' can't be variably modified at file scope */
int a[1 / 0];                   /* a division by zero makes no constant: as GCC has it, a variable size */
