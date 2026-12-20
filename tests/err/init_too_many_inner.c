/* expect: the initialization of 'm' has more items than the object takes */
int m[2][2] = { { 1, 2, 3 } };          /* the inner braces fill m[0] alone */
