/* options: -std=gnu11 */
/* expect: macro 'T' takes at least 2 arguments, but 1 was given */
/* GNU C lets a call leave out the arguments of '...', but not those of a named parameter too. */
#define T(ignored, val, ...) val
T(a)
