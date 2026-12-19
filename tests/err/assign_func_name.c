/* expect: '=' can't change a const object */
void g(void) { __func__[0] = 'x'; }     /* __func__ is a static const char [] */
