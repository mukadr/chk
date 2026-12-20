/* options: -std=gnu11 */
/* expect: 'f' returns incomplete type 'enum E' */
/* A function's definition needs its return type complete. */
enum E f(void)
{
    return 0;
}
enum E { A };
