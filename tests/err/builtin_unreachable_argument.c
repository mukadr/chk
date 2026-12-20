/* options: -std=gnu11 */
/* expect: '__builtin_unreachable' takes 0 arguments, not 1 */
/* __builtin_unreachable takes nothing: (void). */
void f(void) { __builtin_unreachable(1); }
