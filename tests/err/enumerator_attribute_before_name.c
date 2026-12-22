/* options: -std=gnu11 */
/* expect: expected identifier, found '__attribute__' */
/* An enumerator's attributes follow its name: it has no specifiers for them to be among. */
enum E { __attribute__((unused)) A };
