/* options: -std=gnu11 */
/* expect: the argument of '__builtin_counted_by_ref' must be a member of a struct or union */
/* An array that is no member has no counter to name. */
int arr[3];
void f(void) { __builtin_counted_by_ref(arr); }
