/* #include <file> is looked for in the -I directories only. */
#include <angle.h>
#include <include/both.h>           /* tests/include's, though one is next to this file */
#include<dir_next.h>                /* no space needed */
int x = 1 < 2, y = 3 > 2;          /* elsewhere, < and > are operators */
