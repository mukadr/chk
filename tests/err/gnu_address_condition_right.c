/* options: -std=gnu11 */
/* expect: the initialization of 'right' is not a constant, which an object of static storage duration needs */
/* A true address doesn't decide &&, so its right operand must be a constant. */
extern int bad;
static int right = "f" && bad;
