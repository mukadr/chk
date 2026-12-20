/* expect: a '_Generic' association can't have an incomplete type */
/* No object has an incomplete type, so none would select it. */
struct S;
int i;
int x = _Generic(i, struct S: 1, default: 2);
