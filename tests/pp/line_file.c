/* __LINE__ is the number of the line it is on, __FILE__ the name of the file. */
int a = __LINE__;
int b = __LINE__ +
    __LINE__;           /* each one has the line of its own token */
#define LINE __LINE__
int c = LINE;           /* from a macro's body: the line where the macro is used */
const char *f = __FILE__;
#include "include/file.h"
int d = __LINE__;       /* back in this file */
#if __LINE__ == 10 && defined __LINE__ && defined(__FILE__)
int e;                  /* in #if too, and they count as defined */
#endif
#define STR(x) #x
const char *g = STR(__LINE__);  /* # takes the name as written */
#define ID(x) x
int h = ID(__LINE__);   /* an argument is expanded first */
