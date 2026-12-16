/* expect: '#ifdef' without '#endif' */
/* the #endif belongs to the inner #ifndef */
#ifdef A
#ifndef B
int x;
#endif
