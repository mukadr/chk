/* options: -std=gnu11 --target=i386-linux */
/* On i386 a long is as wide as an int, so a negative value no int has makes the enum long long, and one too big for unsigned int unsigned long long. */
enum B { B0 = 0x80000000, B1 = -1 };
enum D { D0 = 1, D1 = 0x100000000 };
