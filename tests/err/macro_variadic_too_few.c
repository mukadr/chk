/* expect: macro 'LOG' takes at least 2 arguments, but 1 was given */
#define LOG(fmt, ...) printf(fmt, __VA_ARGS__)
int x = LOG("hi");
