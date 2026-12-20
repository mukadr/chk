/* options: -std=gnu11 */
/* expect: 'g' is a function, which can't have an initializer */
/* typeof (f) g declares a function, as f's type is a function's: no function has an initializer. */
int f(int);
typeof(f) g = 0;
