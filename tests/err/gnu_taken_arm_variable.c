/* options: -std=gnu11 */
/* expect: the value of enumerator 'E' must be an integer constant expression */
/* The arm ?: takes must still be a constant. */
int g;
enum { E = 1 ? g : 4 };
