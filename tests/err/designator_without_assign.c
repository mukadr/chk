/* expect: expected '=', found '1' */
/* the designators must be followed by '=' before the initializer */
struct Point { int x, y; };
struct Point p = { .x 1 };
