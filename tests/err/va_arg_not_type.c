/* expect: expected type, found '1' */
int f(__builtin_va_list ap) { return __builtin_va_arg(ap, 1); }
