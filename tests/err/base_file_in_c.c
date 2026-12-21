/* expect: '__BASE_FILE__' undeclared */
/* In C, __BASE_FILE__ is no macro, but a name like any other. */
const char *f = __BASE_FILE__;
