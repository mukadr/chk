/* options: -std=gnu11 --target=i386-linux */
/* On i386, __builtin_bswap64 takes and gives unsigned long long, the 64-bit unsigned type there, and size_t is unsigned int. */
unsigned long long f(unsigned long long x)
{
    return __builtin_bswap64(x) + __builtin_strlen("");
}
