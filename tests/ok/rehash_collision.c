/* These two names have the same hash. Grow the table with both in it. */
#define same_lrbxw 1
#define same_vscra 2
#define discard(x)
#define digits(n) discard(n##0 n##1 n##2 n##3 n##4 n##5 n##6 n##7)
#define row(n) digits(n##0) digits(n##1) digits(n##2) digits(n##3) digits(n##4) digits(n##5) digits(n##6) digits(n##7)
#define block(n) row(n##0) row(n##1) row(n##2) row(n##3) row(n##4) row(n##5) row(n##6) row(n##7)
block(a) block(b) block(c) block(d)
#if same_lrbxw != 1 || same_vscra != 2
#error lost a colliding name
#endif
int x;
