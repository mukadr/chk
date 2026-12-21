/* options: --target=i386-linux */
/* expect: static assertion failed: "long long" */
/* The value is compared: a long long is aligned to 4 on i386, not 8. */
_Static_assert(_Alignof(long long) == 8, "long long");
