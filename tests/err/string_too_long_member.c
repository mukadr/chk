/* expect: the initialization of 's' has a string of 5 characters and a '\0', for an array of 4 */
struct S { char name[4]; int n; };
struct S s = { "abcde" };
