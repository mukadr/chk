/* expect: '__FUNCTION__' undeclared */
/* In C, only __func__ is declared in a function body. */
int puts(const char *);
void warn(void) { puts(__FUNCTION__); }
