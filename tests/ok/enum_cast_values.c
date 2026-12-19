/* A value of an enum's type is as its integer type has it: unsigned int's 4294967295 is no long -1. */
enum U { U0 };                  /* no negative value: unsigned int */
int g(long x)
{
    switch (x) {
    case -1:
    case (enum U) -1:           /* 4294967295 */
        break;
    }
    return 0;
}
