/* expect: 'enum E' is used before its enumerators */
enum E { A = sizeof (enum E) }; /* an enum is incomplete until its '}' */
