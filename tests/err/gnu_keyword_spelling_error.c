/* options: -std=gnu11 */
/* expect: expected expression, found '__volatile__' */
/* In GNU C, __volatile__ is the keyword volatile, and no value; an error shows it as it was written. */
int x = __volatile__;
