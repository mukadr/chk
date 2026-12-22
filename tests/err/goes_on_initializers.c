/* expect: the initialization of 'a' uses the value of a void expression */
/* expect: 'missing' undeclared */
/* expect: 'z' is not a member of 'struct S' */
/* expect: the initialization of 's' makes an integer from a pointer */
/* expect: the initialization of 's' has more items than the object takes */
/* expect: the index 5 is past the end of an array of 3 */
/* expect: the initialization of 'b' is not a constant */
/* expect: the initialization of 'text' has a string of 3 characters */
/* expect: a compound literal can't have a function type */
/* chk goes on after an error in an initializer, at the next item whose place is known */
void v(void);
int x;
char *q;
int a = v();
struct S { int x; int y[2]; int w; };
struct S list[] = { missing, 1, 2, 3, 4, 5, 6, 7 };
/* how many items list has isn't known, nor then its size */
int use[sizeof(list) == 0 ? -1 : 1];
struct S s = { .z = 1, 2, 3, .w = (int *)&x, 5, 6, 7 };
int array[3] = { [5] = 1, 2, 3, 4, 5, [0] = 1 };
int b[2] = { x, 1 };
char text[2] = "abc";
int *p = (int (void)) { 0 };
