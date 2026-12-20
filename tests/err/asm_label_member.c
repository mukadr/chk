/* options: -std=gnu11 */
/* expect: expected ';', found 'asm' */
/* Nor does a member. */
struct S { int m asm("n"); };
