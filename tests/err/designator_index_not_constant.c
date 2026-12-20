/* expect: an index designator must be a constant */
int n;
int a[3] = { [n] = 1 };
