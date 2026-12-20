/* options: -std=gnu11 */
/* expect: no integer type has all the values of 'enum E' */
/* chk computes in 64 bits: no 64-bit type holds both -1 and the largest unsigned long, though GCC takes __int128. */
enum E { X = -1, Y = 0xffffffffffffffffUL };
