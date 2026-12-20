/* options: -std=gnu11 */
/* expect: the value of enumerator 'Y' would be one more than the largest an unsigned long long has */
/* One more than the largest 64-bit value needs more bits than chk has. */
enum E { X = 0xffffffffffffffffUL, Y };
