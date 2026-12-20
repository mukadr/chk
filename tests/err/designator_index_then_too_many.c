/* expect: the initialization of 'a' has more items than the object takes */
int a[3] = { [2] = 1, 2 };
