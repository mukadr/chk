#define JOIN(a, b) a ## b
#define TWICE(x) x + x
JOIN(one, two + three)
JOIN(, left + right)
TWICE(JOIN(x, y + z + w + u + v))
