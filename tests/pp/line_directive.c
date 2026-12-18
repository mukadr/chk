/* #line sets the number of the next line, and maybe the name of the file. */
int a = __LINE__;
#line 100
int b = __LINE__;
int c = __LINE__;               /* counting goes on from there */
#line 200 "renamed.c"
const char *d = __FILE__;
int e = __LINE__;
#define LINE 300
#define NAME "macro.c"
#line LINE NAME                 /* macros are expanded first */
int f = __LINE__;
const char *g = __FILE__;
#line 010                       /* decimal, though it starts with a 0; the name stays */
int h = __LINE__;
const char *i = __FILE__;
#include "include/file.h"
const char *j = __FILE__;       /* still found next to this file above; back to #line's name here */
int k = __LINE__;
