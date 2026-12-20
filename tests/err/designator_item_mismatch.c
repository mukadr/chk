/* expect: the initialization of 'q' makes a pointer from an integer that is no null pointer constant */
struct Q { int n; int *p; };
struct Q q = { .p = 1 };
