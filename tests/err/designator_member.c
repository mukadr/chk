/* expect: designated initializers are not C89 */
/* naming the member to initialize is C99 */
struct Point { int x, y; };
struct Point p = { .y = 1 };
