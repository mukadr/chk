/* expect: the initialization of 'b' has more items than the object takes */
struct B { int a : 3; int : 2; };
struct B b = { 1, 2 };                  /* the unnamed bit-field takes no item */
