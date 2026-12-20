/* options: -std=gnu11 --parse-only */
/* Without the semantic phase, __auto_type stays as written: only that phase knows its initializer's type. */
int g;
__auto_type x = g + 1;
const __auto_type y = &g;
