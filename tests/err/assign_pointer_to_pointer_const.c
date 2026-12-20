/* expect: the assignment mixes pointers to different types */
const char **ccpp;
char **cpp;
void f(void) { ccpp = cpp; }    /* const char * and char * are not compatible: only the first level may gain a qualifier */
