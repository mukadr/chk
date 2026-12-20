/* options: -std=gnu11 */
/* expect: invalid suffix "b" on integer constant */
/* 0b needs a digit after it, or the b is a suffix. */
int a = 0b;
