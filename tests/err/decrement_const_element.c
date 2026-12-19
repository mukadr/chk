/* expect: '--' can't change a const object */
const int ca[2] = { 0 };
void g(void) { --ca[1]; }       /* the elements of a const array are const */
