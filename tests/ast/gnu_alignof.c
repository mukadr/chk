/* options: -std=gnu11 */
/* GNU C spells _Alignof __alignof__ and __alignof as well, and takes whatever sizeof takes: an expression too, of its type. A name alone is its object's own alignment, which one of incomplete type has, as a function has. */
struct P { char c; double d; } p;
long arr[3];
int a = __alignof__(long);
int b = __alignof(struct P);
int c = __alignof__ arr;
int d = __alignof__(p.d) + _Alignof(arr[0]);
int e = __alignof__(void *);
int f = __alignof__((struct P) { 0 });
struct Later;
extern struct Later later;
extern int unknown[];
void fn(void);
int g = __alignof__ later + __alignof__ unknown + __alignof__ fn;
