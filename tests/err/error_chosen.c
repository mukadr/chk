/* expect: #error no platform */
/* the usual use: an #else that no supported case reached */
#if defined LINUX
int linux;
#elif defined WINDOWS
int windows;
#else
#error no platform
#endif
