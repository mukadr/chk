/* __LINE__ and __FILE__ are macros (C99 6.10.8), though no #define made them: #ifdef sees them, as defined does. */
#ifdef __LINE__
line_is_defined
#endif
#ifndef __FILE__
file_is_not_defined
#else
file_is_defined
#endif
#if defined(__LINE__) && defined __FILE__
both_defined
#endif
