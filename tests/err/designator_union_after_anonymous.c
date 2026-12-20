/* expect: the initialization of 'an' has more items than the object takes */
struct A { int tag; struct { int lo, hi; }; union { long l; double d; }; };
struct A an = { .hi = 1, 2, 3.5 };      /* 2 fills the union, which takes one item: 3.5 has no place */
