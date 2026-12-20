/* expect: the index 2 is past the end of an array of 2 */
struct Q { int a[2]; };
struct Q q = { .a[2] = 1 };
