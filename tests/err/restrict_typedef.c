/* expect: 't' has restrict on a type that is no pointer to an object, which C doesn't allow */
typedef int T;
restrict T t;
