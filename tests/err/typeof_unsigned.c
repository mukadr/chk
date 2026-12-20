/* options: -std=gnu11 */
/* expect: invalid combination of type specifiers */
/* typeof is a whole set of specifiers, as a typedef name is: unsigned can't come with it. */
unsigned typeof(int) x;
