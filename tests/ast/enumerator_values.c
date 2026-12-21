/* Each enumerator's value is the one given, or one more than the one before: the dump shows it. */
enum A { A0, A1, A2 };                      /* 0, 1, 2 */
enum B { B0 = 5, B1, B2 = B0 + B1, B3 };    /* 5, 6, 11, 12: a value may use those before it */
enum C { C0 = -2, C1, C2 };                 /* -2, -1, 0 */
enum D { D0 = (char) 200, D1 = 'a' };       /* -56 where char is signed; 97 */
enum E { E0 = 2147483647, E1 = -2147483647 - 1 };   /* the largest int and the least */
enum F { F0 = 4294967295u - 4294967294u, F1 = 10L };    /* of any integer type, if an int has the value */
struct P { int x; };
enum G { G0 = sizeof (struct P), G1, G2 = 3, G3 };  /* G0 and G1 known once struct P is laid out */
enum H { H0 = A2 * 10 };                    /* an enumerator of another enum is a constant too */
