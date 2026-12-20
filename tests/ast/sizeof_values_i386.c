/* options: --target=i386-linux */
/* On i386, a long and a pointer are 4 bytes, and a long double 12. */
enum { LONG = sizeof (long), PTR = sizeof (char *), LD = sizeof (long double), ARR = sizeof (long [3]) };
