/* expect: 'm' is declared as a function returning an array, which C doesn't allow */
struct T { int (*m)(void)[2]; };
