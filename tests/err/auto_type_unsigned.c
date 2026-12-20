/* options: -std=gnu11 */
/* expect: invalid combination of type specifiers */
/* __auto_type is the whole type, as a typedef name is: unsigned can't come with it. */
unsigned __auto_type x = 1;
