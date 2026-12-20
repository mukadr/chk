/* expect: the initialization of 'u' has more items than the object takes */
union U { int i; double d; };
union U u = { 1, 2 };                   /* only the first member takes an item */
