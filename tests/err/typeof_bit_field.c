/* options: -std=gnu11 */
/* expect: typeof can't be applied to a bit-field */
/* As with sizeof, a bit-field has no type typeof could name: its width is no part of it. */
struct S { int b : 3; } s;
typeof(s.b) x;
