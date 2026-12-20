/* In C, GCC's other spellings of keywords are ordinary names, reserved for the compiler, but no keywords. */
int __volatile__ = 1;
int __inline__(int __signed__)
{
    return __signed__ + __volatile__;
}
