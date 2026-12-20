/* A pp-number need not be a constant if it never reaches the parser: here it is pasted into a name, or made a string. The kernel's -D__KBUILD_MODNAME=kmod_9p does this. */
#define NAME(x) kmod_ ## x
#define STR(x) #x
int NAME(9p);
const char *s = STR(1.2.3);
