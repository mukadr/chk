/* options: -std=gnu11 */
/* expect: the initialization of 's' is not a constant, which an object of static storage duration needs */
/* Only addresses made of integers are folded: where two objects lie is for the linker. */
int g, h;
int s = &g < &h;
