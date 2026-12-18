/* expect: expected "file" or <file> after '#include', found 'L"x.h"' */
/* a file name is never wide */
#include L"x.h"
