/* expect: 'struct S' is defined twice in one scope: the first body is on line 3 */
struct S;
struct S { int x; };
struct S { int y; };            /* the forward declaration doesn't count as a body */
