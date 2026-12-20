/* options: -std=gnu11 */
/* expect: 'struct S' is defined twice in one scope: the first body is on line 4 */
/* An empty body is a body: a tag may have only one. */
struct S {};
struct S {};
