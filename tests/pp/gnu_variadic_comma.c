/* options: -std=gnu11 */
/* GNU C lets a call leave out a '...''s arguments, comma and all; then ', ##' drops the comma before them, and otherwise joins nothing. */
#define F(fmt, ...) f(fmt, __VA_ARGS__)
#define H(fmt, ...) h(fmt, ## __VA_ARGS__)
#define N(fmt, args...) n(fmt, ## args)
#define TAKE_SECOND(ignored, val, ...) val
#define ONLY(...) only(__VA_ARGS__)
#define JOIN(x, ...) x ## __VA_ARGS__
F(1)
H(1)
H(1, 2, 3)
H(1, )
N(1)
N(1, x)
TAKE_SECOND(a, b)
ONLY()
JOIN(a, b)
JOIN(a)
