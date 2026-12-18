/* #include_next looks in the -I directories after the one the file it is in was found in. */
#include <wrap.h>
#include <quoted_next.h>
#include_next <only_next.h>    /* this file was found in no -I directory: all of them are looked in */
int end;
