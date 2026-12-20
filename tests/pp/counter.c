/* options: -std=gnu11 */
/* GNU C's __COUNTER__ is 0 where it is first expanded, then one more each time, as GCC has it; the kernel's __UNIQUE_ID pastes it into a name. */
int a = __COUNTER__, b = __COUNTER__;
#define PASTE_(a, b) a ## b
#define PASTE(a, b) PASTE_(a, b)
#define UNIQUE(prefix) PASTE(prefix, __COUNTER__)      /* an argument is expanded before it is pasted */
int UNIQUE(id_), UNIQUE(id_);
#if __COUNTER__ == 4 && defined(__COUNTER__)
int in_if;
#endif
#define NAME __COUNTER__
int c = NAME;
