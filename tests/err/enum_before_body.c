/* expect: 'enum E' is used before its enumerators */
enum E *p;                      /* C has no incomplete enum: even a pointer needs it */
enum E { A };
