/* options: -std=gnu11 */
/* expect: 'e' has incomplete type 'enum E' */
/* Nor can a member have it. */
enum E;
struct S { enum E e; };
enum E { A };
