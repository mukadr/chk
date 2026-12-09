/* C99: a comma may follow the last enumerator. */
enum color { RED, GREEN, BLUE, };
enum { ONE = 1, };          /* one enumerator, with a value */
enum flags {
    READ = 1,
    WRITE = 2,
    EXEC = 4,               /* lists written one per line can all end the same way */
};

int main(void)
{
    enum { A, B, } x = B;   /* in a block too */
    return x + EXEC;
}
