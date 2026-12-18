/* expect: expected ',', found ')' */
int f(__builtin_va_list ap) { return __builtin_va_arg(ap); }
