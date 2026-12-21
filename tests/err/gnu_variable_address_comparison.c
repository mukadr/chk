/* options: -std=gnu11 */
/* expect: the value of enumerator 'E' must be an integer constant expression */
/* Nor is an address made of a variable's value. */
int g;
enum { E = (int *)g < (int *)1 };
