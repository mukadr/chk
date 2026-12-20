/* options: -std=gnu11 */
/* expect: invalid digit '2' in binary constant */
/* A binary constant's digits are 0 and 1. */
int a = 0b102;
