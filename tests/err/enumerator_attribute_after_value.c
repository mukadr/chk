/* options: -std=gnu11 */
/* expect: expected '}', found '__attribute__' */
/* GCC takes an enumerator's attributes before its value, not after it. */
enum E { A = 1 __attribute__((unused)), B };
