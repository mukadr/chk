/* options: -std=gnu11 */
/* In GNU C a compound literal that is no array, all of whose items are constants, is a constant value, as GCC has it: the kernel's ratelimit state is initialized with (raw_spinlock_t) { ... } so. */
typedef struct { struct { int val; } raw_lock; } raw_spinlock_t;
struct ratelimit_state { raw_spinlock_t lock; int interval, burst; };
static struct ratelimit_state ratelimit = { .lock = (raw_spinlock_t) { .raw_lock = { 0 }, }, .interval = 2 * 60 * 1000, .burst = 5 };
struct P { int x, y; };
struct P whole = (struct P) { 1, 2 };
struct P qualified = (const struct P) { .y = 1 };
int scalar = (int) { 3 };
int g;
int *address = (int *) { &g };      /* a scalar's item may be an address */
int nested = (int) { (int) { 4 } };
void f(void)
{
    static struct P in_block = (struct P) { 1, 2 };
    (void)in_block;
}
