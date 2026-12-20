/* options: -std=gnu11 */
/* expect: sizeof can't be applied to an incomplete type */
/* Its size isn't known before its enumerators. */
enum E;
unsigned long z = sizeof (enum E);
enum E { A };
