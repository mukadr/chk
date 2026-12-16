/* expect: macro 'ADD' redefined differently */
/* in the body, unlike between the parameters, space or no space makes a difference */
#define ADD(a, b) a + b
#define ADD(a, b) a+b
