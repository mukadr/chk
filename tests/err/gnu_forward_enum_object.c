/* options: -std=gnu11 */
/* expect: 'x' has incomplete type 'enum E', which no body in the file completes */
/* An object of an enum with no enumerators has no size. */
enum E x;
