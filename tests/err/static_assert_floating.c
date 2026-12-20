/* expect: the expression of '_Static_assert' must be an integer constant expression */
/* An integer constant expression has no floating constant but as the operand of a cast. */
_Static_assert(1.0, "floating");
