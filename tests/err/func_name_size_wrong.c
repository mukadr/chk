/* expect: static assertion failed: "wrong" */
/* The size is the function's name's, here 'g' and its '\0'. */
void g(void) { _Static_assert(sizeof __func__ == 1, "wrong"); }
