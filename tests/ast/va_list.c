/* __builtin_va_list is a type the parser knows from the start, for GCC's <stdarg.h>. */
typedef __builtin_va_list __gnuc_va_list;   /* as GCC's <stdarg.h> has it */
typedef __gnuc_va_list va_list;
int vprintf(const char *format, va_list ap);
__builtin_va_list *p;                       /* like any type name */
void f(__builtin_va_list ap)
{
    __builtin_va_list copy;
}
