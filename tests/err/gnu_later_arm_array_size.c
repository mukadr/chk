/* options: -std=gnu11 */
/* expect: 'a' can't be variably modified at file scope */
/* In an array size an arm that is no constant makes it variable, whatever the condition. */
struct S { int a[3]; };
int g;
int a[sizeof(struct S) == 12 ? 4 : g];
