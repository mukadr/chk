/* options: -std=gnu11 */
/* expect: 'f' is declared again with another type: the first is on line 5 */
/* A declaration through typeof has the function's type, which a later declaration must agree with. */
int f(int x);
extern typeof(f) f;
long f(int);
