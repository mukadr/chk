/* A designator names the place its item fills, from the list's object; plain items go on from there,
   at the deepest level first. Each brace list is typed with the object it fills. */
struct P { int x, y; };
struct Q { struct P p; int a[2]; };
struct A { int tag; struct { int lo, hi; }; union { long l; double d; }; };

struct Q q1 = { .p.x = 1, 2, 3 };       /* 2 is p.y, 3 is a[0] */
struct Q q2 = { .a[1] = 4, .p = { 5, 6 } };
struct Q q3 = { .a = { [1] = 7 }, .p.y = 8, 9 };   /* 9 is a[0], after p */
int a[4] = { [2] = 1, 2, [0] = 3, 4 };  /* 2 is a[3], 4 is a[1] */
int again[2] = { 1, [0] = 2 };          /* filling a place twice is valid */
struct A an = { .hi = 1, 2 };           /* hi is in an anonymous struct; 2 goes on to the union after it */
struct A an2 = { .d = 1.5 };            /* a union's other member */
int m[2][2] = { [1][0] = 1, 2 };        /* 2 is m[1][1] */
int big[] = { [9] = 1, 2 };
struct R { struct P p; int *ptr; };
int g;
struct R r1 = { .p.x = 1, 2 };          /* 2 is p.y; at R's level it would be ptr, which takes no 2 */
struct R r2 = { .p.y = 1, &g };         /* p is full, so &g goes on to ptr */
