/* expect: 'struct S' is defined twice in one scope: the first body is on line 2 */
struct S { int x; };
struct S { int y; };
